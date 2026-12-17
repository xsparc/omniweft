# Asset bundle decoder coverage

Run `python tests/assets_oracle_test.py` from the repository root. The
existing proof test checks the complete expected transcript first. A
changed transcript can fail that equality check before binary decoding.

The direct decoder cases use three provenance records sharing two blobs.
Eight legal encodings split adjacent runs differently and reverse the
entry order. Each must reproduce the same manifests and decoded bytes.
Every truncated prefix of the raw and final compressed bundles fails.
Additional cases cover trailing bytes, incomplete pairs, zero runs and
expansion beyond the declared size. A final valid decode checks recovery.

## Review handoff

This extends PR-016 evidence on the asset catalog at base 5180807.
Only the independent Python oracle tests change. Native import, on-disk
format and catalog behavior stay unchanged. The native C++ build requires
the pinned MSVC or Linux Clang toolchain. The hosted native job remains
the integration gate. The mesh editing tests in PR #34 exercise a separate
path and can be reviewed independently.
