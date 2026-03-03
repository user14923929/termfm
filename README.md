# TermFM

Консольный двухпанельный файловый менеджер на C + ncurses с поддержкой ext2 образов.

## Сборка

```bash
git clone <репозиторий>
cd termfm
mkdir build
cd build
cmake ..
make
./termfm
```

## Структура

* `src/` – исходники
* `include/` – заголовки
* `ext2fs_wrapper.c` – чтение ext2 образов
* `ui.c` – интерфейс ncurses
* `panel.c` – логика панели
* `fs.c` – обычная файловая система

## Лицензия

MIT
