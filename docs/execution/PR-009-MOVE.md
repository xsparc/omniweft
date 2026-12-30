# PR-009 · subtree move regression

The December 30 maintenance request covers one CPU regression against
`d5d9799` on `chore/dec30-omniweft`. The draft records the head, commands
and observed results. The hierarchy example links the native test.

A parent at 10 with scale 2 places the child at 12 and grandchild at 18.
Reparenting to a root at −8 with scale 4 gives local offset 5 and scale 0.5
when preserving world space. Preserving local space puts the child at −4
and grandchild at 8. Moving the new root by 6 must shift both by 6 even
after deleting the first root. The rejected two-operation prefix must
preserve the snapshot and canonical bytes before either retry.

The fixture uses only the public typed transaction API. No remote operation,
runtime, dependency or save change. Review the arithmetic and both CI builds
before merging. No physical GPU evidence or maintainer approval claimed.
