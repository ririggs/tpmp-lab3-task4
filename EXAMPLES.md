# Примеры работы с SQLite в C

**Автор:** Кравченко Ирина  
**Группа:** 13 
**Дата:** 2026-03-11

## Список примеров

| # | Файл | Описание |
|---|------|----------|
| 1 | example1_gr13_KravchenkoIrina.c | Подключение к БД, вывод версии SQLite |
| 2 | example2_gr13_KravchenkoIrina.c | Создание таблицы students |
| 3 | example3_gr13_KravchenkoIrina.c | Вставка данных (INSERT) |
| 4 | example4_gr13_KravchenkoIrina.c | Выборка данных с callback функцией |
| 5 | example5_gr13_KravchenkoIrina.c | Параметризованный запрос (prepared statement) |
| 6 | example6_gr13_KravchenkoIrina.c | Демонстрация AUTOCOMMIT и TRANSACTION |

## Компиляция

### c Xcode CLT (стандартный путь)
```bash```
gcc exampleX_gr13_KravchenkoIrina.c -o exampleX -lsqlite3