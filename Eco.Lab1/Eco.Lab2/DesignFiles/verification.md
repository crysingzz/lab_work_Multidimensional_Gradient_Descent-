# Проверка лабораторной работы 2 после согласования с 001.InsideACOM

Платформа: macOS 27.0.1, arm64; Apple Clang 21.0.0. Дата проверки: 25 октября 2026 года. Собственные компоненты собирались с `-std=c89 -O2 -Wall -Wextra -Werror -fno-stack-protector`.

## Сборка и реальные результаты

`sh Eco.Lab1/Eco.Lab2/AssemblyFiles/Mac/build-native.sh` завершилась кодом 0. Она пересобрала A–E, EcoLab1, EcoLab2 и оба консольных клиента, запустила UnitTest № 76, UnitTest № 2 и отдельный отрицательный контроль. Выборка фактического вывода:

```text
LAB76_NATIVE_BUILD_AND_TEST_OK
EcoLab2 [IEcoLab2; controlling IUnknown]
`-- aggregate --> EcoLab1 [IEcoLab1; same IUnknown]
    |-- aggregate --> B [IEcoCalculatorX; same IUnknown]
    `-- include --> E [IEcoCalculatorY; own IUnknown]
        `-- include --> D [IEcoCalculatorX/Y; own IUnknown]
            `-- include --> C [IEcoCalculatorX/Y; own IUnknown]
                `-- include --> A [IEcoCalculatorX; own IUnknown]
  EcoLab1 -> B        8      -2
  EcoLab1 -> E       15       3
  EcoLab2 Calculate: 3+5=8, 3-5=-2, 3*5=15, 15/5=3
QI matrices: EcoLab1 6x6; EcoLab2 7x7; canonical Unknown OK
Aggregated EcoLab1 optimizer: 1D quadratic converged to 1
LAB2_ACOM_UNITTEST_OK
LAB2_ACOM_UNITTEST_FAILED code=208
LAB2_NEGATIVE_CONTROL_FAILED_AS_EXPECTED
LAB2_NATIVE_BUILD_AND_TEST_OK
```

`LAB2_ACOM_UNITTEST_FAILED code=208` выдал только отдельный бинарный файл, собранный с намеренно неверным ожидаемым результатом. Скрипт проверил его ненулевой статус. Дерево и числа печатаются после проверок соответствующих объектов и операций. Для повторного просмотра: `Eco.Lab1/Eco.Lab2/BuildFiles/Mac/arm64/NativeRelease/EcoLab2Test`.

`sh Eco.Lab1/AssemblyFiles/Mac/check-visualization.sh` вернул `LAB76_VISUALIZATION_CHECK_OK`. `sh Eco.Lab1/Eco.Lab2/AssemblyFiles/Mac/check-no-libc.sh` вернул `LAB2_COMPONENTS_NO_LIBC_OR_TEMPLATE_MARKERS_OK`: проверены собственные исходники, шаблонные маркеры и неразрешённые символы объектных файлов через `nm -u`. У публичных X/Y установлены учебные IID `93221116-2248-4742-AE06-82819447843D` и `BD6414C2-9096-423E-A90C-04D77AFD1CAD`; старые проектные IID отсутствуют в новых IDL и заголовках.

`git diff --exit-code` для старых `IEcoLab1.h`, `IEcoArtificialIntelligence.h`, `IEcoOptimizationTrace.h`, `IEcoVector.h`, `IdEcoLab1.h` вернул 0: их опубликованный ABI не изменён. `openspec validate align-lab2-with-insideacom --strict` сообщил о действительности нового контракта; ранее созданный change `implement-lab2-acom-composition` остаётся историей первоначальной реализации и не описывает текущий калькуляторный ABI.

`leaks -q --atExit -- Eco.Lab1/Eco.Lab2/BuildFiles/Mac/arm64/NativeRelease/EcoLab2Test` завершился кодом 0 и сообщил `192 nodes malloced for 31 KB`, `0 leaks for 0 total leaked bytes`. Утилита также сообщила `Process is not debuggable`; из-за системных ограничений это не полное доказательство отсутствия утечек. В песочнице её первый запуск не смог получить task port, повторный запуск с системным доступом завершился успешно.

Обновлённый `Lab2-report.docx` прошёл проверку ZIP-структуры и экспорт Pages в PDF. Просмотрены обе страницы A4, полученные из итогового экспорта `pdftoppm`; обрезки, наложения и пустой последней страницы нет. Штатный `render_docx.py` навыка документов не запустился из-за отсутствующего Python-пакета `pdf2image`, поэтому использованы Pages и Poppler.

`xcodebuild` не доступен при установленном Command Line Tools; успешная сборка Xcode не заявляется. Учебные бинарные A–E не подключались: их интерфейсные IID/сигнатуры учтены, но совместимость проектных CID с преподавательскими бинарниками не проверялась.
