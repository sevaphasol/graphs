# Учебное задание по графам

## ТЗ

На вход подается текстовый файл с описанием графа в формате:
`[Номер узла][разделитель][номер узла преемника][разделитель][номер узла преемника] и т.д.`

Пример:

```text
3 5 7 2
5 9
7 9
```

Означает следующий граф:

```text
      Node3
    /  |   \
Node5 Node7 Node2
 \    /
  Node9
```

Задание:

1. Построить граф на основе списков смежности
2. Достроить узлы Start и End (связать все подграфы в единый граф)
3. Убедиться, что данный граф ациклический
4. Провести топологическую сортировку данного графа.
5. Построить дерево доминаторов данного графа 
6. Построить дерево постдоминаторов данного графа

Результатирующие графы должны выводиться в формате graphviz

## Сборка

```sh
git submodule update --init --recursive
cmake -S . -B build
cmake --build build --parallel
```

## Примеры

### `examples/diamond/`

![Граф с двумя ветвями](examples/diamond/graph.svg)

[Дерево доминаторов](examples/diamond/graph_dominators.svg) · [Дерево постдоминаторов](examples/diamond/graph_postdominators.svg)

### `examples/disconnected/`

![Граф с несколькими компонентами](examples/disconnected/graph.svg)

[Дерево доминаторов](examples/disconnected/graph_dominators.svg) · [Дерево постдоминаторов](examples/disconnected/graph_postdominators.svg)

### `examples/interwoven/`

![Граф с переплетёнными путями](examples/interwoven/graph.svg)

[Дерево доминаторов](examples/interwoven/graph_dominators.svg) · [Дерево постдоминаторов](examples/interwoven/graph_postdominators.svg)