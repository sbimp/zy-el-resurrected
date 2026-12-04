# Zy-El: Resurrected

**Неофициальная адаптация Zy-El 4.5 для Diablo II: Resurrected**  
`Альфа 0.11.4` · `D2R 3.3.93847` · `Windows · офлайн`

Zy-El — мод, в котором куб и экипировка определяют развитие персонажа не меньше, чем навыки. Этот проект переносит его крафт, предметы и долгую прогрессию в Resurrected. Это адаптация, а не побайтовый порт: ограничения нового движка меняют часть механик.

[Скачать мод](https://github.com/sbimp/zy-el-resurrected/releases/tag/v0.11.4-alpha) · [Что уже есть](#что-уже-есть) · [Руководство](#руководство) · [Исходники](docs/ARCHITECTURE.md) · [Статус](#статус)

## Скачать мод

[Zy-El: Resurrected 0.11.4 Alpha для Windows](https://github.com/sbimp/zy-el-resurrected/releases/tag/v0.11.4-alpha) — скачайте ZIP, распакуйте его целиком и запустите `ZyEl-Setup.exe` двойным щелчком. Установщик собирает мод из совместимых локальных D2R 3.3.93847, Zy-El 4.5 и D2RLoader 1.3.1-beta. Точные требования, запуск и SHA-256 — на странице релиза и в `INSTALL-RU.txt`.

## Что уже есть

| Система | В альфе |
| --- | --- |
| Прогрессия | До 1023 уровней; собственные правила наград, опыта и золота |
| Крафт | Куб 10×10, рецепты Zy-El, постеры, талисманы и 7514 записей рунных слов в справочнике |
| Хранение | Инвентарь 10×8, 55 общих страниц сундука |
| Адаптация | Русское оформление, HD/SD-интерфейс, адаптация Warlock, Telekinesis и сопротивления потере маны |

## Руководство

[Скачать руководство игрока (PDF, русский)](docs/ZyEl_Resurrected_Guide_RU_2026.pdf) — книга Александра Решетникова, редакция 2026: от первых рецептов до механик прогрессии и индекса рунных слов. Руководство не требуется для работы исходников. Иллюстрация обложки — созданный для проекта Demon Box (ImageGen).

## Исходники

- [`src/launcher/PlayZyEl.cs`](src/launcher/PlayZyEl.cs) — Windows-лаунчер: проверяет совместимость загрузчика и профиль, затем запускает его напрямую, без CMD.
- [`src/rules/gold_rules.h`](src/rules/gold_rules.h) — расчёт максимума золота в личном сундуке с учётом формата сохранения.
- [`src/rules/mana_resist.h`](src/rules/mana_resist.h) — расчёт сопротивления потере маны. Рядом — автономный тест двух путей расчёта.
- [Архитектура, сборка примеров и зависимости](docs/ARCHITECTURE.md).

## Статус

Альфа для офлайн-игры. Полное прохождение и баланс ещё не подтверждены; перенос оригинальных карт и части 3D-моделей не завершён. В ветке `main` — выбранные исходники; установщик с плагинами мода доступен отдельно в GitHub Releases. В комплекте нет клиента игры, загрузчика, эмулятора и сохранений.

Оригинальный Zy-El — **Kato**; адаптация 4.5 — **Montex**; вклад в русскоязычные материалы — **mahatmaQL**. Порт и руководство: **Александр Решетников**. Проект не связан с Blizzard Entertainment.

## English summary

Zy-El: Resurrected is an unofficial offline adaptation of Zy-El 4.5 for Diablo II: Resurrected. Alpha 0.11.4 brings extended progression, a larger inventory and cube, and Zy-El crafting to the compatible 3.3.93847 build. The repository showcases selected source files; the mod installer is available in GitHub Releases and requires compatible local inputs. It includes a Windows launcher example and selected gameplay rules. The player guide is in Russian.
