# Spec Delta

## Purpose

Demonstrate the assignment's calculator interfaces and actual inclusion and aggregation across A–E, EcoLab1, and EcoLab2 while retaining the first laboratory's optimizer contract.

## ADDED Requirements

### Requirement: Teaching calculator ABI

`IEcoCalculatorX` SHALL have IID `93221116-2248-4742-AE06-82819447843D` and methods after `IEcoUnknown`: `int32_t Addition(me, int16_t a, int16_t b)` and `int16_t Subtraction(me, int16_t a, int16_t b)`. `IEcoCalculatorY` SHALL have IID `BD6414C2-9096-423E-A90C-04D77AFD1CAD` and methods `int32_t Multiplication(me, int16_t a, int16_t b)` and `int16_t Division(me, int16_t a, int16_t b)`. The interfaces SHALL be declared first in IDL and then in matching C headers, with `ECOCALLMETHOD` and `me` first. The old project-specific X/Y IID SHALL remain unused and SHALL NOT be assigned to these different signatures.

#### Scenario: Assignment example
- **WHEN** the console client obtains X through `IEcoLab1::QueryInterface` and invokes `Addition(pIX, 3, 5)`
- **THEN** the direct numeric return is `8` with no output pointer or status argument

### Requirement: Calculator roles and composition

Distinct project CIDs A–E SHALL each create a real ACOM object. A and B SHALL provide X; B SHALL support external aggregation. C and D SHALL provide X and Y; E SHALL provide Y. C SHALL include A, D SHALL include C, E SHALL include D, and EcoLab1 SHALL include E and aggregate B. EcoLab2 SHALL aggregate EcoLab1. `EcoLab1` and `EcoLab2` are display names for the existing `Eco.Lab1` and `Eco.Lab2` components, not new CIDs. Every included object SHALL retain a separate canonical `IEcoUnknown`; every publicly aggregated interface SHALL use the controlling outer `IEcoUnknown`.

#### Scenario: All assignment components participate
- **WHEN** the client creates EcoLab2 and queries X, Y, and `IEcoLab1`
- **THEN** addition/subtraction route through aggregated B, multiplication/division through included E→D→C, and the graph also contains A under C

#### Scenario: Factory and interface identity
- **WHEN** the client creates each A–E by CID and traverses every IID it provides
- **THEN** self, reverse and transitive `QueryInterface` calls succeed, unknown IID calls fail without an output pointer, and each instance has one stable canonical `IEcoUnknown`

### Requirement: Arithmetic and checked adapter

For `int16_t` operands, X and Y SHALL return exact addition and multiplication results. Subtraction outside the `int16_t` range SHALL clamp to its nearest endpoint. Division SHALL truncate toward zero; division by zero SHALL return `0`, and the sole overflowing pair `-32768 / -1` SHALL clamp to `32767`. These last three rules are project decisions because the teaching interface has no error return. `IEcoLab2::Calculate` SHALL retain its published checked `double_t` signature: it SHALL reject nonfinite operands with `ERR_ECOCALCULATOR_NONFINITE`, reject finite nonintegral or out-of-range operands with `ERR_ECO_INVALIDARG`, reject zero division with `ERR_ECOCALCULATOR_DIVIDE_BY_ZERO`, and never publish a partial result. Valid operands SHALL be dispatched to X or Y and returned as `double_t`.

#### Scenario: Four operations and zero division
- **WHEN** the client invokes X on `3,5`, Y on `3,5` and `15,5`, and checked `Calculate` on `15,0`
- **THEN** it receives `8`, `-2`, `15`, `3`, and checked error `1201` with zero output respectively

#### Scenario: Domain and bounds
- **WHEN** the client passes fractional, out-of-range, NaN or infinity operands to `Calculate`, or overflow pairs to the direct-return methods
- **THEN** `Calculate` returns the specified error and clears output; direct-return subtraction/division apply the documented clamps

### Requirement: Preserved optimizer and observable verification

The existing `IEcoLab1`, `IEcoArtificialIntelligence`, `IEcoVector`, and `IEcoOptimizationTrace` IID, method order and behavior, plus `CID_EcoLab1`, SHALL remain unchanged. The console UnitTest SHALL exercise all A–E, EcoLab1 and EcoLab2; complete supported-IID matrices; reference balance and failure cleanup; a negative control; and the existing Lab 76 regression. Its printed tree and Word report SHALL use `EcoLab1`, `EcoLab2`, `IEcoCalculatorX`, `IEcoCalculatorY` and describe the actual graph.

#### Scenario: Regression and report
- **WHEN** the native Mac arm64 build script runs
- **THEN** both laboratory UnitTests pass, the negative control fails as expected, and the Lab 2 report describes the same interface ABI, graph, results and limitations seen in the run
