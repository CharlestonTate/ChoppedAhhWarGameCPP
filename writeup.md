# War Card Game

## Project Overview

This is a console-based implementation of the classic two-player card game "War" written in C++. The project demonstrates extensive use of the C++ Standard Template Library (STL) including containers, iterators, and algorithms.

## Game Rules

War is played with a standard 52-card deck between two players.

### Setup
- The deck is shuffled and split evenly between both players (26 cards each)
- Each player has a face-down pile of cards

### Gameplay
1. Each round, both players flip their top card simultaneously
2. The player with the higher-ranked card wins both cards
3. Won cards go to the bottom of the winner's pile
4. The game continues until one player has all 52 cards

### War (Tie Situation)
When both players reveal cards of equal rank:
- Each player places 3 cards face-down (if possible)
- Each player then reveals a 4th card face-up
- The player with the higher face-up card wins all cards in play
- If the face-up cards also tie, another war is triggered
- If a player doesn't have enough cards to complete a war, they lose immediately

## Technical Implementation

### Data Structures Used
- `std::array` - Initial deck creation and shuffling
- `std::queue` - Player draw piles (FIFO)
- `std::stack` - Temporary storage during wars
- `std::list` - Card history and logging
- `std::map` - Statistics tracking
- `std::set` - Round tracking and player tags

### Key Features
- Automatic gameplay with verbose mode option
- Comprehensive statistics tracking
- Round-by-round battle history
- Safe round limit to prevent infinite games

The game will prompt you for player names, verbose mode preference, and maximum rounds before automatically playing through to completion.

## Project Requirements

- Implemented entirely in C++
- Heavy use of STL containers and algorithms
- No use of std::vector (intentional constraint)
- Heavily commented for readability
- Demonstrates iterator usage and algorithm functions

## Author

Student: Charleston, Tate
Instructor: Mark Lehr

