# Design

## Context

See proposal.md. The existing project has a working Mac arm64 ACOM build and a checked `double_t` calculator draft. The assignment's `001.InsideACOM` headers instead define X/Y with direct integer returns. The original `IEcoLab1` and optimizer must retain their ABI. All new component code must remain C89 and use `IEcoMemoryAllocator1` rather than libc.

## Goals / Non-Goals

**Goals:** make the public X/Y calls and the composition graph recognizable from the assignment; preserve real aggregation identities and the Lab 76 regression; keep one simple calculator implementation with five factories.

**Non-Goals:** import 3,800 lines of legacy course source or its outdated success constant; promise binary compatibility with the previous unsubmitted X/Y draft; rename the existing EcoLab1 CID, factory, or on-disk component.

## Decisions

1. **Use the teaching X/Y IID and direct-return method signatures.** The PDF demonstrates `c = pIX->pVTbl->Addition(pIX, 3, 5)` and the course headers provide the precise types. This intentionally replaces only the unsubmitted Lab 2 calculator draft; it never reuses its old IID. The old optimizer/public Lab 1 interfaces are untouched.
2. **Keep five distinct project CIDs.** The course C is a version replacement sharing A's CID; the PDF rubric asks to demonstrate A–E together. Distinct CIDs allow one console run to query all five. This is a project decision, not a claim of binary identity with course A–E.
3. **Use one acyclic graph:** `EcoLab2 --aggregate--> EcoLab1`; `EcoLab1 --aggregate--> B(X)` and `EcoLab1 --include--> E(Y) --include--> D(X,Y) --include--> C(X,Y) --include--> A(X)`. This matches figure 2's outer B/X aggregation plus E/Y inclusion; the PDF note permits nested variations. C uses A for X, D uses C for X/Y, E uses D for Y. B computes X itself. No placeholder component is counted as participation.
4. **Separate public and nondelegating Unknown.** The owner retains one nondelegating reference on each aggregated child; the child borrows `pIUnkOuter`. Public `QueryInterface/AddRef/Release` on B and EcoLab1 delegate to the controlling outer. Inner Unknown handles destruction and querying child interfaces without recursion. Included objects retain one ordinary reference and preserve their own identity.
5. **Handle integer errors without changing the teaching interface.** A direct integer return has no status slot. The project defines division by zero as `0`, clamps overflowing subtraction and `-32768/-1`, and makes `IEcoLab2::Calculate` the checked API. The adapter accepts only finite integral `double_t` values in `int16_t` range, checks zero division, then calls X/Y. It clears output before any error. Alternatives of silent narrowing or changing X/Y to out-parameters would fail the PDF example.
6. **Keep submission in one folder.** The five factories remain in `Eco.Lab1/DependenciesFiles/Eco.Calculators`, and the separate EcoLab2 component remains at `Eco.Lab1/Eco.Lab2`. The labels shown to a reader omit punctuation, while the established Eco component IDs and folder paths stay fixed.

## Risks / Trade-offs

- [Old project-specific X/Y source clients need recompilation] → Record the ABI correction in the report and use the course IID only for the new public X/Y headers.
- [Direct-return division cannot distinguish zero from a legitimate zero result] → Document the project rule and verify `IEcoLab2::Calculate` returns error 1201 for zero division.
- [Composition or references could form a cycle] → B and EcoLab1 borrow outer Unknown; the owner retains only the child's nondelegating pointer. UnitTest compares canonical Unknown and verifies final Release and fault cleanup.
- [Lab 76 startup now depends on calculator factories] → Register A–E before EcoLab1 in its native test client and rerun the unchanged optimizer checks.

## Migration Plan

Write IDL and matching C headers first; update calculator roles and routing; then update EcoLab1 and EcoLab2 callers, tests, and report. Rebuild all Mac arm64 static libraries and clients in one command. No persisted data migration exists. Rollback restores the previous Lab 2 draft files; the published Lab 76 ABI needs no rollback.
