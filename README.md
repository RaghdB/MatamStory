This repository is the implementation of the 4th 02340124 - Introduction to Systems Programming - Technion Homework in Winter 2024-2025. The homework received full grade.

![UML_drawing](UML_drawing.png)
---
# MatamStory

**MatamStory** is a C++17 object-oriented game project inspired by MapleStory.
The project implements a turn-based multiplayer role-playing game where players choose character jobs and personalities, face recurring events, fight monsters, gain rewards, and compete on a dynamic leaderboard.

## Project Overview

MatamStory is played by 2 to 6 players. Each player controls a character with a name, job, personality type, level, force, health points, and coins. The game progresses in rounds, where each active player experiences one event per turn.

Events can be monster encounters or special events. During monster encounters, players compare their combat power against the monster’s strength. Winning grants levels and coins, while losing causes damage. Special events affect players differently depending on their job and personality.

The game continues until a player reaches level 10 or all players are knocked out.

## Highlights

* Full C++17 object-oriented game implementation.
* Designed around clean class separation and extensibility.
* Uses design principles such as top-down design and the Open-Closed Principle.
* Supports multiple player jobs and character behavior types.
* Implements turn-based gameplay with recurring event cycles.
* Includes monster encounters, special events, and nested monster packs.
* Maintains and displays a leaderboard after every round.
* Reads game configuration from external input files.
* Uses supplied utility functions for standardized game output.
* Encourages proper Git workflow with branches, commits, and repository logs.

## Main Features

### Players

Each player has:

* A unique character name.
* A selected job.
* A selected personality type.
* Level, force, health points, maximum health points, and coins.
* A formatted character description.

The supported jobs are:

* `Warrior`
* `Archer`
* `Magician`

The supported personality types are:

* `Responsible`
* `RiskTaking`

### Jobs

Jobs affect how players behave in combat and special events.

* Warriors have higher maximum health and stronger close-range combat power.
* Archers start with extra coins.
* Magicians benefit from magical events such as Solar Eclipse.

### Character Types

Character behavior affects decision-making during events.

* Responsible characters choose safer options.
* RiskTaking characters prefer higher-risk, higher-reward choices.

### Events

The game supports two main types of events:

#### Monster Encounters

Players may encounter monsters and fight them based on combat power.

Supported monsters include:

* `Snail`
* `Slime`
* `Balrog`
* `Pack`

A `Pack` can contain multiple monsters and may also contain nested packs. Its power, loot, and damage are calculated from all monsters inside it.

#### Special Events

Special events affect only the player whose turn it is.

Supported special events include:

* `SolarEclipse`
* `PotionsMerchant`

### Game Flow

The game is divided into rounds.

During each round:

1. Active players take turns in their input order.
2. Each player experiences the next event in the event list.
3. Events repeat cyclically when the end of the event list is reached.
4. Knocked-out players stop participating in future rounds.
5. A leaderboard is printed after the round ends.

The game ends when:

* At least one player reaches level 10, or
* All players are knocked out.

If a player reaches level 10, the top-ranked player on the leaderboard is declared the winner. Otherwise, the game ends with no winner.

## Leaderboard Rules

Players are ranked by:

1. Higher level.
2. Higher number of coins.
3. Lexicographically smaller name.

Knocked-out players still appear in the leaderboard according to the same ranking rules.

## Input Files

The game receives two input files:

### Events File

Contains the ordered list of events used throughout the game.
The list must contain at least two events.

Example:

```text
Snail
Pack 2 Slime Slime
Balrog
SolarEclipse
PotionsMerchant
```

Invalid event files should cause an exception with:

```text
Invalid Events File
```

### Players File

Contains the player list in turn order.

Each player is defined as:

```text
<Name> <Job> <Character>
```

Example:

```text
Daniel Warrior Responsible
Regev Magician RiskTaking
Baraa Archer RiskTaking
```

The game must contain at least 2 players and at most 6 players.

Invalid player files should cause an exception with:

```text
Invalid Players File
```

## Required Interfaces

The project includes required interfaces for the main game components.

### `MatamStory`

Responsible for managing the full game.

Required methods:

* Constructor receiving event and player input streams.
* `play()` to run the game until completion.

### `Player`

Represents a player character.

Required methods include:

* `getName()`
* `getLevel()`
* `getForce()`
* `getHealthPoints()`
* `getCoins()`
* `getDescription()`

### `Event`

Represents a game event.

Required method:

* `getDescription()`

## Technologies

* Language: C++17
* Object-oriented programming
* STL containers and algorithms
* Smart pointers
* Exception handling
* File parsing
* UML-based design planning
* Design patterns where appropriate

## Build

The project is expected to compile with:

```bash
g++ --std=c++17 -O MatamStory -Wall -pedantic-errors -Werror -DNDEBUG *.cpp -I./Players -I./Events Events/*.cpp Players/*.cpp -I.
```

## Running Tests

Example run:

```bash
./MatamStory tests/test1.events tests/test1.players > test1.out
```

Compare output with the expected result:

```bash
diff --strip-trailing-cr -B -Z test1.out tests/test1.expected
```
