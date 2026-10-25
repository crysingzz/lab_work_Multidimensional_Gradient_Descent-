# Eco.Lab1 и лабораторная работа 2

Все собственные исходники двух работ находятся в этом каталоге:

```text
Eco.Lab1/
├── SharedFiles/, HeaderFiles/, SourceFiles/       компонент Eco.Lab1
├── UnitTestFiles/                                  тест задания № 76
├── DependenciesFiles/Eco.Calculators/              проектные A–E
└── Eco.Lab2/                                      отдельный ACOM-компонент
    ├── SharedFiles/, SourceFiles/
    ├── UnitTestFiles/                              тест задания 2
    └── DesignFiles/Lab2-report.docx                отчёт задания 2
```

Папки вложены для удобства сдачи. `Eco.Lab1`, `Eco.Lab2` и A–E остаются
отдельными ACOM-компонентами со своими CID и фабриками. Публичный `IEcoLab1`
не менялся. Для нативной сборки Mac ARM рядом с `Eco.Lab1/` нужен исходный
`Eco.Framework/`.

В схеме и консольном выводе компоненты обозначены `EcoLab1` и `EcoLab2`.
`IEcoCalculatorX` выполняет сложение/вычитание, `IEcoCalculatorY` —
умножение/деление. `EcoLab1` агрегирует B (X) и включает E (Y);
`EcoLab2` агрегирует `EcoLab1`.

Из каталога `Dev` запустить оба консольных UnitTest и отрицательный контроль:

```sh
sh Eco.Lab1/Eco.Lab2/AssemblyFiles/Mac/build-native.sh
```

Показать схему включения и агрегирования повторно после сборки:

```sh
Eco.Lab1/Eco.Lab2/BuildFiles/Mac/arm64/NativeRelease/EcoLab2Test
```
