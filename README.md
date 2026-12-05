# VotV Multiplayer

> **AI / translation notice:** This README was created with the assistance of AI. The Russian translation was also generated using AI and cannot be independently verified by the project maintainer. Please excuse any mistakes or awkward wording. If something seems unclear or incorrect, please refer to the [English version](#english), which is the authoritative version.
>
> **KI- und Übersetzungshinweis:** Diese README wurde mit Unterstützung von KI erstellt. Auch die russische Übersetzung wurde mithilfe von KI angefertigt und kann vom Projektverantwortlichen nicht unabhängig überprüft werden. Bitte entschuldigt mögliche Fehler oder unpassende Formulierungen. Im Zweifelsfall gilt die [englische Fassung](#english).
>
> **Примечание об ИИ и переводе:** этот файл README подготовлен с помощью искусственного интеллекта. Перевод на русский язык также выполнен с помощью ИИ. Руководитель проекта не может самостоятельно и независимо проверить точность русского перевода. Пожалуйста, не судите строго, если встретите ошибки или неудачные формулировки. Если что-то кажется непонятным или неверным, обращайтесь к [английской версии](#english): именно она является основной.

**Explore the unknown. Together.**

![Game version](https://img.shields.io/badge/Voices_of_the_Void-0.10.0__2-7355B5?style=flat-square)
![Players](https://img.shields.io/badge/Co--op-2%E2%80%938_players-478B72?style=flat-square)
![Development](https://img.shields.io/badge/Status-Early_development-orange?style=flat-square)
![License](https://img.shields.io/badge/License-MIT-blue?style=flat-square)

[English](#english) · [Deutsch](#deutsch) · [Русский](#русский) · [Issues](../../issues) · [Releases](../../releases)

---

## English

### About the project

**VotV Multiplayer** is an open-source community project with a simple goal: bring a reliable, authentic cooperative multiplayer experience to **Voices of the Void**, initially targeting game version **0.10.0_2**.

Voices of the Void is a game built around isolation, mysterious signals, exploration, everyday work at a remote research station and unexpected encounters. We want players to experience all of that together with their friends without losing what makes the original game special.

Imagine maintaining the station together, investigating unusual signals, travelling to remote locations, sharing the workload and experiencing unexplained events as a group. One player might be working at the base while another is exploring the surrounding area. Everyone should feel like a genuine participant in the same world.

This project is a **multiplayer mod, not a gameplay overhaul**. We want to preserve the atmosphere, story, difficulty, environments and existing mechanics of the original game wherever possible.

### Development progress

**0% — verified progress toward the first stable multiplayer release**

`░░░░░░░░░░░░░░░░░░░░` **0%**

| Area | Status |
| --- | --- |
| Project vision and initial planning | ✅ Completed |
| Multiplayer foundations | 📋 Planned |
| Player and world synchronization | 📋 Planned |
| Original game mechanics and equipment | 📋 Planned |
| Multiplayer save system | 📋 Planned |
| Multiplayer menus and administration | 📋 Planned |
| Communication and mod compatibility | 📋 Planned |
| Performance, testing and stabilization | 📋 Planned |
| First stable release | ⏳ Not yet available |

**Current phase:** Initial project setup.

The percentage reflects verified implementation and testing progress toward the planned first stable release, not the amount of planning completed or code written. It will be updated as milestones are implemented and validated. A completed project plan does not mean the mod is already playable.

The project may build on existing multiplayer work, but compatibility and functionality for the target game version have not yet been confirmed in this repository.

### Our vision: Vanilla first

We believe that multiplayer should complement the original experience rather than replace it.

- Preserve the original gameplay loop, story, atmosphere and difficulty.
- Keep the original world, vehicles, equipment, items and upgrade systems.
- Make existing game mechanics work reliably with multiple players.
- Support new and changed mechanics introduced in the target game version.
- Avoid unnecessary automation, balancing changes and unrelated content.
- Introduce multiplayer-specific additions only where they improve the cooperative experience.

Our long-term goal is for multiplayer to feel like a natural part of Voices of the Void.

### Planned features

All features below are **development goals**, not a list of currently working functionality.

#### Cooperative gameplay

- Play together with friends in the same research station and surrounding world.
- Support sessions of up to **eight players, including the host**, with initial testing starting in smaller groups.
- Allow players to join or leave an ongoing session without requiring a world restart.
- Share the original objectives, station responsibilities and world progression.
- Let every player explore the world and contribute in their own way.

#### Players and personal progression

- Individual inventories, equipment, health, hunger, energy and other personal status values.
- Support for the inventory and player mechanics of version 0.10.0_2.
- Personal player data associated with persistent identities in each world.
- Configurable multiplayer death and respawn rules.
- Shared time progression: all connected players must sleep before time is accelerated.

#### The original world, together

- Shared, consistent world state and reliable interactions with objects.
- Synchronized station equipment, computers, terminals, signals and upgrades.
- Optional simultaneous access to supported computers and devices, configurable by the host.
- Consistent original economy and purchasing behavior.
- Original vehicles with their existing seating arrangements, correct animations and reliable synchronization.
- No added passenger seats, custom vehicles or changes to vehicle performance.
- Shared global story events and encounters, while keeping personal effects player-specific where appropriate.

#### Persistent multiplayer worlds

- Host-managed world saves and personal player data.
- Restore individual inventories and relevant player state when returning to a world.
- Preserve the original save experience as closely as possible.
- Provide safeguards against lost items, corrupted saves and interrupted sessions.

#### Hosting and player management

- Player-hosted sessions using a familiar connection experience.
- Configurable player limits, with a maximum of eight players.
- Host-controlled multiplayer settings and permissions.
- Player management, including administrator and moderator roles, kicks and bans.
- Multiplayer menus designed to fit the original game's visual style without redesigning existing interfaces.
- Dedicated server support as a potential future milestone, subject to feasibility.

#### Communication

- In-game text chat and session messages.
- Optional proximity-based voice chat in a later development phase.
- Push-to-talk, individual volume controls and muting.
- Host-controlled communication settings.

#### Compatibility with other mods

We want the project to coexist with as many community mods as reasonably possible. **People Multipack** is a particular priority for compatibility testing.

The original game will always come first. Additional mod compatibility will be introduced and verified progressively; support for a specific third-party mod is not guaranteed until it has been tested.

### Development approach

The project will be developed step by step, with stability and quality taking priority over the number of features.

Development is **AI-assisted**. Artificial intelligence is used to help write, review and improve code and documentation. Project direction, testing and release decisions remain under human oversight.

We aim to make development transparent through updates to this repository and its progress indicator. Features will only be described as working once there is sufficient evidence from practical testing.

**Multiplayer foundation and credits:** This project plans to build on [Multivoid by VOTV-MP](https://github.com/VOTV-MP/Multivoid) as its initial technical foundation, retaining compatible components and adapting them to Voices of the Void 0.10.0_2. We acknowledge the original Multivoid contributors and their work. VotV Multiplayer is an independent project, not an official Multivoid release. Any reuse of third-party code will respect its applicable licenses, copyright notices and permissions.

### Availability and community

This project is currently in its initial development phase. **There is no playable release of this project confirmed at this time.**

Visitors are welcome to follow development, star the repository, suggest improvements and report problems as test builds become available. Useful feedback should focus on multiplayer functionality, reliability and preserving the original game experience.

- Follow development here on GitHub.
- Use [GitHub Issues](../../issues) for feedback and relevant reports.
- Check [Releases](../../releases) for future published builds.

There is no promised release date. We prefer to release a stable multiplayer experience rather than rush an unfinished build.

### License and disclaimer

Original code published by this project is provided under the [MIT License](LICENSE). Third-party code and assets remain subject to their respective licenses. The license does not grant rights to redistribute the original game or its assets.

VotV Multiplayer is an unofficial, independent community project. It is not an official Voices of the Void multiplayer update and is not affiliated with or endorsed by the game's developers. Voices of the Void and its original content belong to their respective rights holders.

Players will need their own legitimate copy of the supported game version.

---

## Deutsch

### Über das Projekt

**VotV Multiplayer** ist ein quelloffenes Community-Projekt mit einem einfachen Ziel: eine zuverlässige, authentische Koop-Multiplayer-Erfahrung für **Voices of the Void** zu ermöglichen. Als erste Zielversion ist **0.10.0_2** vorgesehen.

Voices of the Void lebt von seiner Isolation, mysteriösen Signalen, Erkundung, der täglichen Arbeit an einer abgelegenen Forschungsstation und unerwarteten Begegnungen. Wir möchten, dass Spieler all das gemeinsam mit ihren Freunden erleben können, ohne dass das verloren geht, was das Originalspiel besonders macht.

Stellt euch vor, gemeinsam die Station instand zu halten, ungewöhnliche Signale zu untersuchen, abgelegene Orte zu erkunden, die Arbeit aufzuteilen und unerklärliche Ereignisse als Gruppe zu erleben. Während ein Spieler in der Basis arbeitet, kann ein anderer die Umgebung erkunden. Jeder soll sich als gleichwertiger Teil derselben Spielwelt fühlen.

Dieses Projekt ist ein **Multiplayer-Mod und kein Gameplay-Overhaul**. Die Atmosphäre, Geschichte, Schwierigkeit, Umgebung und bestehenden Spielmechaniken des Originals sollen so weit wie möglich erhalten bleiben.

### Entwicklungsfortschritt

**0 % — bestätigter Fortschritt bis zur ersten stabilen Multiplayer-Version**

`░░░░░░░░░░░░░░░░░░░░` **0 %**

| Bereich | Status |
| --- | --- |
| Projektvision und grundlegende Planung | ✅ Abgeschlossen |
| Multiplayer-Grundlagen | 📋 Geplant |
| Spieler- und Weltsynchronisation | 📋 Geplant |
| Originale Spielmechaniken und Ausrüstung | 📋 Geplant |
| Multiplayer-Spielstandsystem | 📋 Geplant |
| Multiplayer-Menüs und Administration | 📋 Geplant |
| Kommunikation und Mod-Kompatibilität | 📋 Geplant |
| Performance, Tests und Stabilisierung | 📋 Geplant |
| Erste stabile Version | ⏳ Noch nicht verfügbar |

**Aktuelle Phase:** Grundlegende Projekteinrichtung.

Die Prozentanzeige beschreibt den bestätigten Implementierungs- und Testfortschritt bis zur geplanten ersten stabilen Version, nicht den Umfang der abgeschlossenen Planung oder die Menge geschriebenen Codes. Sie wird aktualisiert, sobald Meilensteine umgesetzt und überprüft wurden. Eine abgeschlossene Projektplanung bedeutet nicht, dass der Mod bereits spielbar ist.

Das Projekt kann auf bestehender Multiplayer-Arbeit aufbauen. Die Kompatibilität und Funktionalität für die Zielversion wurden in diesem Repository jedoch noch nicht bestätigt.

### Unsere Vision: Vanilla zuerst

Multiplayer soll das originale Spielerlebnis ergänzen und nicht ersetzen.

- Den ursprünglichen Spielablauf, die Geschichte, Atmosphäre und Schwierigkeit beibehalten.
- Die originale Welt, Fahrzeuge, Geräte, Gegenstände und Upgrades erhalten.
- Bestehende Spielmechaniken zuverlässig für mehrere Spieler nutzbar machen.
- Neue und geänderte Mechaniken der Zielversion berücksichtigen.
- Unnötige Automatisierungen, Balancing-Änderungen und themenfremde Inhalte vermeiden.
- Multiplayer-spezifische Ergänzungen nur dort einführen, wo sie das gemeinsame Spielerlebnis verbessern.

Langfristig soll sich der Multiplayer wie ein natürlicher Bestandteil von Voices of the Void anfühlen.

### Geplante Funktionen

Alle nachfolgend genannten Funktionen sind **Entwicklungsziele**, keine Liste bereits funktionierender Inhalte.

#### Gemeinsames Spielerlebnis

- Gemeinsam mit Freunden in derselben Forschungsstation und der umgebenden Welt spielen.
- Sitzungen mit bis zu **acht Spielern einschließlich Host**, wobei die ersten Tests in kleineren Gruppen erfolgen.
- Einer laufenden Sitzung beitreten oder diese verlassen, ohne die Welt neu starten zu müssen.
- Originale Aufgaben, Verantwortlichkeiten und den Weltfortschritt miteinander teilen.
- Jeder Spieler kann die Welt erkunden und auf seine eigene Weise zur Zusammenarbeit beitragen.

#### Spieler und persönlicher Fortschritt

- Individuelle Inventare, Ausrüstung, Gesundheit, Hunger, Energie und weitere persönliche Statuswerte.
- Unterstützung der Inventar- und Spielermechaniken aus Version 0.10.0_2.
- Persönliche Spielerdaten, die dauerhaft einem Spieler in der jeweiligen Welt zugeordnet werden.
- Konfigurierbare Todes- und Respawn-Regeln.
- Gemeinsamer Zeitfortschritt: Die Zeit wird erst beschleunigt, wenn alle verbundenen Spieler schlafen.

#### Die originale Welt gemeinsam erleben

- Gemeinsamer, konsistenter Weltzustand und zuverlässige Gegenstandsinteraktionen.
- Synchronisierte Stationsausrüstung, Computer, Terminals, Signale und Upgrades.
- Optionaler gleichzeitiger Zugriff auf unterstützte Computer und Geräte, einstellbar durch den Host.
- Konsistentes originales Wirtschafts- und Einkaufssystem.
- Originale Fahrzeuge mit ihren bestehenden Sitzmöglichkeiten, korrekten Animationen und zuverlässiger Synchronisation.
- Keine zusätzlichen Beifahrersitze, neuen Fahrzeuge oder Leistungsänderungen.
- Gemeinsame globale Story-Ereignisse und Begegnungen, während persönliche Effekte bei Bedarf individuell bleiben.

#### Dauerhafte Multiplayer-Spielstände

- Zentrale Verwaltung der Welt- und persönlichen Spielerdaten durch den Host.
- Wiederherstellung individueller Inventare und relevanter Spielerzustände beim erneuten Beitritt.
- Das ursprüngliche Speichererlebnis möglichst weitgehend erhalten.
- Schutz vor Gegenstandsverlusten, beschädigten Spielständen und unterbrochenen Sitzungen.

#### Hosting und Spielerverwaltung

- Spielergehostete Sitzungen mit einem vertrauten Verbindungssystem.
- Konfigurierbares Spielerlimit von maximal acht Spielern.
- Durch den Host verwaltete Multiplayer-Einstellungen und Berechtigungen.
- Spielerverwaltung einschließlich Administrator- und Moderatorrollen, Kicks und Banns.
- Multiplayer-Menüs im passenden Stil des Originalspiels, ohne bestehende Oberflächen neu zu gestalten.
- Dedicated-Server-Unterstützung als möglicher zukünftiger Meilenstein, sofern technisch umsetzbar.

#### Kommunikation

- Ingame-Textchat und Sitzungsnachrichten.
- Optionaler entfernungsabhängiger Sprachchat in einer späteren Entwicklungsphase.
- Push-to-Talk, individuelle Lautstärkeeinstellungen und Stummschaltung.
- Durch den Host konfigurierbare Kommunikationseinstellungen.

#### Kompatibilität mit anderen Mods

Das Projekt soll mit möglichst vielen Community-Mods zusammenarbeiten. **People Multipack** hat dabei eine besondere Priorität für die Kompatibilitätstests.

Das Originalspiel steht immer an erster Stelle. Die zusätzliche Mod-Kompatibilität wird schrittweise umgesetzt und überprüft. Die Unterstützung eines bestimmten Drittanbieter-Mods ist nicht garantiert, solange keine erfolgreichen Tests vorliegen.

### Entwicklungsansatz

Das Projekt wird schrittweise entwickelt. Stabilität und Qualität haben Vorrang vor der Anzahl der Funktionen.

Die Entwicklung erfolgt **KI-gestützt**. Künstliche Intelligenz wird eingesetzt, um bei der Erstellung, Überprüfung und Verbesserung von Code und Dokumentation zu unterstützen. Projektentscheidungen, Tests und Veröffentlichungen bleiben unter menschlicher Aufsicht.

Wir möchten die Entwicklung durch Aktualisierungen dieses Repositorys und seiner Fortschrittsanzeige transparent machen. Funktionen werden erst als funktionsfähig bezeichnet, wenn ausreichende praktische Testergebnisse vorliegen.

**Multiplayer-Grundlage und Danksagung:** Dieses Projekt soll auf [Multivoid von VOTV-MP](https://github.com/VOTV-MP/Multivoid) als anfänglicher technischer Grundlage aufbauen. Kompatible Komponenten werden beibehalten und an Voices of the Void 0.10.0_2 angepasst. Wir danken den ursprünglichen Multivoid-Mitwirkenden für ihre Arbeit. VotV Multiplayer ist ein unabhängiges Projekt und keine offizielle Multivoid-Veröffentlichung. Bei der Übernahme fremden Codes werden die jeweils geltenden Lizenzen, Copyright-Hinweise und Berechtigungen beachtet.

### Verfügbarkeit und Community

Dieses Projekt befindet sich derzeit in der anfänglichen Entwicklungsphase. **Aktuell ist noch keine spielbare Version dieses Projekts bestätigt.**

Interessierte können die Entwicklung verfolgen, dem Repository einen Stern geben, Verbesserungsvorschläge einreichen und Fehler melden, sobald Testversionen verfügbar sind. Hilfreiches Feedback sollte sich auf die Multiplayer-Funktionalität, Zuverlässigkeit und den Erhalt des originalen Spielerlebnisses konzentrieren.

- Verfolgt die Entwicklung hier auf GitHub.
- Nutzt [GitHub Issues](../../issues) für Feedback und relevante Meldungen.
- Unter [Releases](../../releases) findet ihr künftig veröffentlichte Versionen.

Es gibt kein verbindliches Veröffentlichungsdatum. Wir möchten lieber eine stabile Multiplayer-Erfahrung veröffentlichen als überstürzt eine unfertige Version herausbringen.

### Lizenz und rechtlicher Hinweis

Der eigene, von diesem Projekt veröffentlichte Code steht unter der [MIT-Lizenz](LICENSE). Fremder Code und fremde Inhalte unterliegen weiterhin ihren jeweiligen Lizenzen. Die Lizenz gewährt keine Rechte zur Weiterverbreitung des Originalspiels oder seiner Inhalte.

VotV Multiplayer ist ein inoffizielles, unabhängiges Community-Projekt. Es ist kein offizielles Multiplayer-Update für Voices of the Void und steht in keiner offiziellen Verbindung zu den Entwicklern des Spiels. Voices of the Void und seine originalen Inhalte gehören den jeweiligen Rechteinhabern.

Spieler benötigen eine eigene rechtmäßig bezogene Kopie der unterstützten Spielversion.

---

## Русский

### О проекте

**VotV Multiplayer** — это проект сообщества с открытым исходным кодом. Его цель проста: создать надёжный кооперативный мультиплеер для **Voices of the Void**, сохранив дух оригинальной игры. В первую очередь мод разрабатывается для версии **0.10.0_2**.

Voices of the Void — игра об изоляции, загадочных сигналах, исследовании окружающего мира, повседневной работе на отдалённой научной станции и неожиданных встречах. Мы хотим, чтобы игроки могли пережить всё это вместе с друзьями, не теряя того, что делает оригинальную игру особенной.

Представьте, что вы вместе обслуживаете станцию, изучаете необычные сигналы, отправляетесь в отдалённые места, распределяете обязанности и сталкиваетесь с необъяснимыми событиями. Пока один игрок работает на базе, другой может исследовать окрестности. Каждый должен чувствовать себя полноценным участником событий в общем игровом мире.

Это **мультиплеерный мод, а не глобальная переработка игрового процесса**. Мы стремимся максимально сохранить атмосферу, сюжет, сложность, окружение и существующие механики оригинальной игры.

### Ход разработки

**0 % — подтверждённый прогресс на пути к первому стабильному релизу мультиплеера**

`░░░░░░░░░░░░░░░░░░░░` **0 %**

| Направление | Статус |
| --- | --- |
| Концепция проекта и первоначальное планирование | ✅ Завершено |
| Основы мультиплеера | 📋 Запланировано |
| Синхронизация игроков и мира | 📋 Запланировано |
| Оригинальные игровые механики и оборудование | 📋 Запланировано |
| Система сохранений в мультиплеере | 📋 Запланировано |
| Меню мультиплеера и администрирование | 📋 Запланировано |
| Общение и совместимость с модами | 📋 Запланировано |
| Оптимизация производительности, тестирование и повышение стабильности | 📋 Запланировано |
| Первый стабильный релиз | ⏳ Пока недоступен |

**Текущий этап:** начальная подготовка проекта.

Процент показывает прогресс реализации и тестирования, подтверждённый на пути к запланированному первому стабильному релизу, а не объём завершённого планирования или количество написанного кода. Он будет обновляться по мере выполнения и проверки этапов разработки. Завершённое планирование не означает, что в мод уже можно играть.

Проект может опираться на существующие наработки в области мультиплеера, однако их совместимость с целевой версией игры и работоспособность в рамках этого репозитория пока не подтверждены.

### Наша концепция: оригинальная игра прежде всего

Мы считаем, что мультиплеер должен дополнять оригинальный игровой процесс, а не заменять его.

- Сохранять основной игровой цикл, сюжет, атмосферу и сложность оригинала.
- Сохранять оригинальный мир, транспорт, оборудование, предметы и систему улучшений.
- Обеспечивать надёжную работу существующих игровых механик в многопользовательском режиме.
- Поддерживать новые и изменённые механики целевой версии игры.
- Избегать излишней автоматизации, изменений игрового баланса и постороннего контента.
- Добавлять функции, предназначенные специально для мультиплеера, только там, где они улучшают совместную игру.

Наша долгосрочная цель — сделать так, чтобы мультиплеер воспринимался как естественная часть Voices of the Void.

### Запланированные функции

Все перечисленные ниже функции — **цели разработки**, а не список уже работающих возможностей.

#### Совместная игра

- Игра с друзьями на одной научной станции и в общем окружающем мире.
- Поддержка сессий численностью до **восьми игроков, включая хоста**; первоначальное тестирование будет проводиться в небольших группах.
- Возможность присоединяться к текущей сессии и выходить из неё без перезапуска игрового мира.
- Совместное выполнение оригинальных заданий, распределение обязанностей на станции и общий прогресс в мире.
- Возможность для каждого игрока исследовать мир и вносить собственный вклад в совместную игру.

#### Игроки и личный прогресс

- Отдельные инвентари, экипировка, показатели здоровья, голода, энергии и другие индивидуальные параметры.
- Поддержка механик инвентаря и персонажей версии 0.10.0_2.
- Привязка личных данных игроков к постоянным идентификаторам в каждом игровом мире.
- Настраиваемые правила смерти и возрождения в мультиплеере.
- Общее течение времени: игровое время ускоряется только тогда, когда все подключённые игроки спят.

#### Оригинальный мир в совместной игре

- Единое, согласованное состояние игрового мира и надёжное взаимодействие с предметами.
- Синхронизация оборудования станции, компьютеров, терминалов, сигналов и улучшений.
- Опциональный одновременный доступ к поддерживаемым компьютерам и устройствам, настраиваемый хостом.
- Согласованная работа оригинальной игровой экономики и системы покупок.
- Оригинальный транспорт с предусмотренными в игре посадочными местами, корректными анимациями и надёжной синхронизацией.
- Без добавления пассажирских мест, нового транспорта и изменений его характеристик.
- Общие сюжетные события и встречи, затрагивающие весь игровой мир, при сохранении индивидуальных эффектов для отдельных игроков там, где это необходимо.

#### Сохранение многопользовательских миров

- Хранение сохранений игрового мира и личных данных игроков на стороне хоста.
- Восстановление индивидуальных инвентарей и соответствующих параметров персонажей при возвращении в игровой мир.
- Максимальное сохранение привычного для оригинальной игры процесса сохранения.
- Меры защиты от потери предметов, повреждения сохранений и сбоев при прерывании игровых сессий.

#### Создание игровых сессий и управление игроками

- Сессии, создаваемые игроками, с привычным способом подключения.
- Настраиваемое ограничение числа игроков — не более восьми.
- Настройки мультиплеера и права доступа, которыми управляет хост.
- Управление игроками, включая роли администраторов и модераторов, исключение из сессии и блокировку доступа.
- Меню мультиплеера в визуальном стиле оригинальной игры без переработки существующих интерфейсов.
- Поддержка выделенных серверов как возможный будущий этап разработки, если это окажется технически осуществимым.

#### Общение

- Внутриигровой текстовый чат и сообщения о событиях сессии.
- Опциональный голосовой чат, в котором слышимость зависит от расстояния между игроками, на более позднем этапе разработки.
- Передача голоса по нажатию клавиши (Push-to-Talk), индивидуальная регулировка громкости и отключение звука отдельных игроков.
- Настройки общения, которыми управляет хост.

#### Совместимость с другими модами

Мы стремимся обеспечить совместимость проекта с максимально возможным числом модов сообщества. Особое внимание при тестировании совместимости будет уделено **People Multipack**.

Оригинальная игра всегда будет в приоритете. Совместимость с дополнительными модами будет реализовываться и проверяться постепенно. Поддержка конкретного стороннего мода не гарантируется до проведения успешных тестов.

### Подход к разработке

Проект будет развиваться поэтапно. Стабильность и качество важнее количества функций.

Разработка ведётся **с помощью искусственного интеллекта (ИИ)**. ИИ используется для написания, проверки и улучшения кода и документации. Определение направления проекта, тестирование и решения о выпуске новых версий остаются под контролем человека.

Мы хотим сделать процесс разработки прозрачным, обновляя этот репозиторий и индикатор прогресса. Функции будут считаться работоспособными только при наличии достаточных результатов практического тестирования.

**Основа мультиплеера и благодарности:** на начальном этапе мы планируем использовать [Multivoid от VOTV-MP](https://github.com/VOTV-MP/Multivoid) в качестве основы проекта, сохраняя совместимые компоненты и адаптируя их к Voices of the Void 0.10.0_2. Мы благодарим разработчиков и других участников оригинального проекта Multivoid за их работу. VotV Multiplayer — независимый проект, а не официальный релиз Multivoid. При использовании стороннего кода будут соблюдаться применимые лицензии, требования к сохранению уведомлений об авторских правах и условия полученных разрешений.

### Доступность и сообщество

Проект находится на начальном этапе разработки. **На данный момент ни одна версия проекта не подтверждена как пригодная для игры.**

Все желающие могут следить за разработкой, поставить звезду репозиторию, предлагать улучшения и сообщать о проблемах по мере появления тестовых сборок. Мы особенно приветствуем отзывы о работе мультиплеера, его надёжности и сохранении оригинального игрового опыта.

- Следите за разработкой здесь, на GitHub.
- Используйте [GitHub Issues](../../issues) для обратной связи и сообщений о проблемах, относящихся к проекту.
- В разделе [Releases](../../releases) в будущем будут публиковаться сборки проекта.

Конкретная дата релиза пока не объявлена. Мы предпочитаем выпустить стабильный мультиплеер, а не торопиться с публикацией недоработанной версии.

### Лицензия и правовая информация

Собственный код, публикуемый в рамках этого проекта, распространяется по [лицензии MIT](LICENSE). Сторонний код и ресурсы по-прежнему регулируются соответствующими лицензиями. Лицензия проекта не предоставляет прав на распространение оригинальной игры или её ресурсов.

VotV Multiplayer — неофициальный, независимый проект сообщества. Он не является официальным многопользовательским обновлением Voices of the Void, не связан с разработчиками игры и не имеет их официального одобрения. Voices of the Void и оригинальный контент игры принадлежат соответствующим правообладателям.

Каждому игроку потребуется собственная легально полученная копия поддерживаемой версии игры.
