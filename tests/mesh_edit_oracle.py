#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Independent literal geometry oracle for the native deformation example."""
import argparse
import copy
import struct
import tempfile
from pathlib import Path

from assets_oracle import asset
from gltf_oracle import bounds, glb, manifest, matrix
from hierarchy_oracle import Evidence as PriorEvidence
from sdk_test_support import ROOT, Failure, digest, exact, require, strict_json, main_guard


def source_bytes():
    primitive = {'attributes': {'POSITION': 0}, 'indices': 1}
    document = {
        'asset': {'version': '2.0'}, 'buffers': [{'byteLength': 42}],
        'bufferViews': [{'buffer': 0, 'byteLength': 36}, {'buffer': 0, 'byteOffset': 36, 'byteLength': 6}],
        'accessors': [
            {'bufferView': 0, 'componentType': 5126, 'count': 3, 'type': 'VEC3', 'min': [-1,0,0], 'max': [1,2,0]},
            {'bufferView': 1, 'componentType': 5123, 'count': 3, 'type': 'SCALAR'}],
        'meshes': [{'primitives': [primitive, primitive]}],
        'nodes': [{'translation': [4,1,0], 'scale': [2,1,1], 'children': [1]},
                  {'mesh': 0, 'translation': [1,0,0], 'rotation': [0,0,1,0]},
                  {'mesh': 0, 'translation': [100,0,0]}],
        'scenes': [{'nodes': [0]}], 'scene': 0,
    }
    binary = struct.pack('<9f3H', -1,0,0, 1,0,0, 0,2,0, 0,1,2) + b'\x00\x00'
    return glb(document, binary)


def expected():
    raw = source_bytes()
    primitive = {'positions': [[-1.0,0.0,0.0],[1.0,0.0,0.0],[0.0,2.0,0.0]],
                 'indices': [0,1,2], 'material': None, 'bounds': bounds([-1,0,0],[1,2,0])}
    before = {
        'revision': 0, 'topology_revision': 1,
        'source_asset': asset(manifest(raw, 'generated:mesh-edit/triangle'))['id'], 'source_hash': digest(raw),
        'roots': [0], 'meshes': [[copy.deepcopy(primitive), copy.deepcopy(primitive)]],
        'nodes': [
            {'mesh': None, 'children': [1], 'world_matrix': matrix(2,1,1,4,1,0), 'world_bounds': None},
            {'mesh': 0, 'children': [], 'world_matrix': matrix(-2,-1,1,6,1,0), 'world_bounds': bounds([4,-1,0],[8,1,0])},
            {'mesh': 0, 'children': [], 'world_matrix': matrix(1,1,1,100,0,0), 'world_bounds': bounds([99,0,0],[101,2,0])}],
        'world_bounds': bounds([4,-1,0],[8,1,0]),
    }
    after = copy.deepcopy(before)
    after['revision'] = 1
    after['meshes'][0][0]['positions'] = [[-2.0,0.0,3.0],[1.0,0.0,0.0],[0.0,4.0,0.0]]
    after['meshes'][0][0]['bounds'] = bounds([-2,0,0],[1,4,3])
    after['nodes'][1]['world_bounds'] = bounds([4,-3,0],[10,1,3])
    after['nodes'][2]['world_bounds'] = bounds([98,0,0],[101,4,3])
    after['world_bounds'] = bounds([4,-3,0],[10,1,3])
    final = copy.deepcopy(after)
    final['revision'] = 2
    final['meshes'][0][0]['positions'][0] = [-1.0,0.0,0.0]
    final['meshes'][0][0]['bounds'] = bounds([-1,0,0],[1,4,0])
    final['nodes'][1]['world_bounds'] = bounds([4,-3,0],[8,1,0])
    final['nodes'][2]['world_bounds'] = bounds([99,0,0],[101,4,0])
    final['world_bounds'] = bounds([4,-3,0],[8,1,0])
    codes = ['REVISION_CONFLICT', 'TOPOLOGY_CONFLICT', 'INVALID_ELEMENT', 'NONFINITE_VALUE', 'DUPLICATE_ELEMENT']
    return {'schema_version': 1, 'example': 'meshes.deform', 'seed': 7, 'verified': True,
            'before': before, 'accepted': {'committed': True, 'revision': 1, 'code': ''}, 'after': after,
            'rejected': [{'receipt': {'committed': False, 'revision': 1, 'code': code},
                          'snapshot': copy.deepcopy(after)} for code in codes],
            'recovered': {'committed': True, 'revision': 2, 'code': ''}, 'final': final}


def validate(actual):
    exact(actual, expected(), 'mesh deformation result')


class Evidence(PriorEvidence):
    def __init__(self, directory, executable):
        super().__init__(directory, executable)
        for name in ('tests/mesh_edit_oracle.py', 'tests/mesh_edit_oracle_test.py',
                     'tests/mesh_edit_native_test.cpp', 'tests/gltf_oracle.py', 'tests/assets_oracle.py'):
            self.sources[name] = digest((ROOT / name).read_bytes())
        self.manifest.update(work_item='PR-019', example='meshes.deform', source_sha256=self.sources,
            limitations=['Volatile native editor; source identity records original provenance.',
                         'No topology, renderer/collider, remote SDK, persistent edited assets or GPU claim.'])


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--executable', required=True, type=Path)
    parser.add_argument('--evidence', type=Path)
    args = parser.parse_args()
    evidence = Evidence(args.evidence, args.executable)
    try:
        evidence.bind_executable('example', args.executable)
        with tempfile.TemporaryDirectory(prefix='ow-deform-') as temporary:
            output = Path(temporary) / 'example'
            tail = ['--example', 'meshes.deform', '--headless', '--seed', '7', '--verify', '--output']
            command = [str(args.executable), *tail, str(output)]
            result = evidence.run(command, ['<examples>', *tail, '<output>'])
            require(result.returncode == 0, 'deformation example executes')
            actual_bytes = (output / 'result.json').read_bytes()
            actual = strict_json(actual_bytes)
            validate(actual)
            exact((output / 'input.glb').read_bytes(), source_bytes(), 'independent source GLB bytes')
            result = evidence.run(command, ['<examples>', *tail, '<existing-output>'])
            require(result.returncode != 0, 'existing evidence output rejected')
            exact((output / 'result.json').read_bytes(), actual_bytes, 'earlier output preserved')
            evidence.retain_json('native/actual.json', actual)
            evidence.retain_json('native/expected.json', expected())
        evidence.finish('passed')
        print('mesh edit oracle passed: ' + str(len(evidence.manifest['assertions'])) + ' assertions')
        return 0
    except Failure as error:
        evidence.finish('failed', str(error))
        raise
    except Exception:
        evidence.finish('failed', 'unexpected private internal error')
        raise


if __name__ == '__main__':
    raise SystemExit(main_guard(main))
