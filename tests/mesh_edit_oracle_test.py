#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Prove independent checks reject plausible corrupted deformation outputs."""
import unittest
from mesh_edit_oracle import expected, validate
from sdk_test_support import Failure


class OracleTests(unittest.TestCase):
    def test_literal_expected_result_passes(self):
        validate(expected())

    def test_corruption_rejected(self):
        mutations = [
            lambda r: r['after']['meshes'][0][0]['positions'][0].__setitem__(0, -1.0),
            lambda r: r['after']['meshes'][0][1]['positions'][1].__setitem__(1, 9.0),
            lambda r: r['after']['meshes'][0][0]['indices'].__setitem__(2, 0),
            lambda r: r['after']['world_bounds']['maximum'].__setitem__(0, 101.0),
            lambda r: r['after']['nodes'][2]['world_bounds']['minimum'].__setitem__(0, 99.0),
            lambda r: r['after'].__setitem__('source_hash', '0'*64),
            lambda r: r['after'].__setitem__('topology_revision', 2),
            lambda r: r['rejected'][0]['receipt'].__setitem__('committed', True),
            lambda r: r['rejected'][2]['snapshot'].__setitem__('revision', 2),
            lambda r: r['final']['world_bounds']['maximum'].__setitem__(2, 3.0),
            lambda r: r.__setitem__('verified', False),
        ]
        for index, mutate in enumerate(mutations):
            with self.subTest(index=index):
                actual = expected()
                mutate(actual)
                with self.assertRaises(Failure):
                    validate(actual)


if __name__ == '__main__':
    unittest.main()
