# Tasks

## 1. Calculator ABI and graph

- [x] 1.1 Replace Lab 2 X/Y draft declarations in IDL, then C headers, with the teaching IID and direct-return signatures; compile a call matching the PDF example and confirm old X/Y IID are absent.
- [x] 1.2 Reassign A–E roles and real inclusion/aggregation edges in the calculator implementation; verify all five CID factories create the specified X/Y interfaces and the actual inner operations are called.
- [x] 1.3 Route EcoLab1 X through aggregated B and Y through included E without changing its original public ABI; verify canonical Unknown and an optimizer regression.
- [x] 1.4 Adapt EcoLab2's checked `Calculate` to the integer X/Y domain and specified errors; verify valid arithmetic, fractions, bounds, NaN/Inf and division by zero.

## 2. Demonstration and documentation

- [x] 2.1 Update the console UnitTest and fault injection for the new roles, complete QI matrices, reference balance, real graph, integer boundaries and negative control; run both positive and deliberately failing variants.
- [x] 2.2 Update the printed visualization, README and separate Lab 2 Word report to use EcoLab1/EcoLab2 and X/Y names and describe the actual graph; render and inspect all DOCX pages.

## 3. Integration checks

- [x] 3.1 Run the native Mac arm64 build and both Lab 76/Lab 2 clients with zero warnings; confirm native success markers and actual arithmetic output.
- [x] 3.2 Run the no-libc/object-symbol check, template-marker scan, old ABI diff, and strict OpenSpec validation; record only observed results and limitations.
