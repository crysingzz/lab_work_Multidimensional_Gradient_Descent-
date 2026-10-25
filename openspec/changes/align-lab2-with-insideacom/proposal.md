# Proposal

## Why

The current Lab 2 demonstration uses project-specific `IEcoCalculatorX/Y` signatures and gives B a Y interface. The assignment's diagrams and the `001.InsideACOM` teaching components use X for addition/subtraction, Y for multiplication/division, and B as an aggregatable X component. The submitted demonstration should use those names and the teaching interface ABI so its `QueryInterface` calls match the assignment example.

## What Changes

- **BREAKING for the unsubmitted Lab 2 calculator draft:** replace its project-specific X/Y IID and checked `double_t` methods with the teaching X/Y IID and direct-return `int16_t` arithmetic ABI. The previous draft IID are not reused for a different contract.
- Reassign the project A–E roles and composition so B provides X, D/E provide Y, and the EcoLab1 object exposes X by aggregating B and Y by including E. All A–E participate in the demonstrated graph.
- Keep published `IEcoLab1`, optimizer interfaces, `CID_EcoLab1`, and their VTbl order unchanged. Keep `IEcoLab2::Calculate` as the checked `double_t` adapter; validate that its operands fit the integer calculator domain.
- Update the console UnitTest, displayed diagram, Mac arm64 build verification, and separate Lab 2 Word report to describe the actual graph and ABI.

## Capabilities

### New Capabilities

- `insideacom-calculator-composition`: teaching X/Y ABI, A–E roles, inclusion/aggregation through EcoLab1 and EcoLab2, arithmetic and identity checks.

### Modified Capabilities

None. The earlier Lab 2 delta is superseded for its calculator ABI and graph by this explicit correction; no main spec has yet been synced.

## Impact

The Lab 2 calculator IDL/headers, project calculator implementation, EcoLab1 calculator composition, EcoLab2 adapter, UnitTest, build evidence, OpenSpec delta, and Lab 2 report change together. Existing Lab 76 public interfaces and optimizer behavior remain intact. Source clients compiled against the earlier project-specific X/Y draft must rebuild for the teaching ABI.
