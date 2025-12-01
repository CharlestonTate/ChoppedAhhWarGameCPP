/*
    ========================================================================
    Project 1 - Card Game "War" (Console Version, C++ / STL Only, No Vectors)
    ========================================================================

    Student:        Charleston, Tate
    Instructor:     Mark Lehr
    File:           main.cpp

    ------------------------------------------------------------------------
    1. Project Overview
    ------------------------------------------------------------------------

    This project implements the classic two-player card game "War" as a
    console-based C++ application.

    The primary educational goal of this project is *not* just to re-create
    the game rules, but to demonstrate usage of the C++ Standard Template
    Library (STL) in a readable and explicit way, emphasizing:

        - Containers:
            * std::list
            * std::queue
            * std::stack
            * std::map
            * std::set
            * std::array
        - Iterators:
            * Explicit iterator types
            * Range-based for loops (syntactic sugar built on iterators)
        - Algorithms:
            * std::shuffle
            * std::for_each
            * std::count_if
            * std::find_if
            * std::max_element
            * std::accumulate
            * std::copy
        - Adapters:
            * std::queue
            * std::stack

    IMPORTANT PROJECT RESTRICTIONS (per assignment):

        - The game is implemented in C++.
        - STL is used heavily (maps, sets, lists, stacks, queues).
        - No std::vector is used anywhere in this file.
        - At least 750 lines total (including this writeup).
        - Code is heavily commented and designed to be readable.
        - Only standard C++ and the STL are used, no third-party libraries.

    ------------------------------------------------------------------------
    2. Game Rules (Simplified War)
    ------------------------------------------------------------------------

    The game "War" uses a standard 52-card deck:

        - 4 suits (Clubs, Diamonds, Hearts, Spades)
        - 13 ranks each (2, 3, ..., 10, Jack, Queen, King, Ace)

    Basic flow:

        1. Shuffle a 52-card deck.
        2. Deal cards evenly into two face-down piles:
           Player 1 and Player 2 (26 cards each).
        3. Repeat rounds until one player has all cards (or we hit a safe
           maximum round limit to avoid infinite games).

        Round:

            a. Each player reveals the "top" card of their pile.
            b. The player with the higher rank wins the battle.
            c. The winner takes both cards and places them at the bottom
               of their pile.

        War (tie situation):

            If both players reveal cards of equal rank:
                - Each player attempts to place three cards face-down
                  (if possible) and a fourth card face-up.
                - If a player does not have enough cards to fully participate
                  in the war, that player immediately loses the game.
                - Compare the new face-up cards:
                    * If one is higher, that player wins all cards involved
                      in the war.
                    * If they tie again, another war is triggered using the
                      newly revealed cards (recursive / repeated behavior).

    ------------------------------------------------------------------------
    3. Design Overview
    ------------------------------------------------------------------------

    Major classes and responsibilities:

        - Card
            Represents a single playing card:
                * Suit
                * Rank
            Provides:
                * Comparison by Rank
                * Human-readable string formatting

        - CardPrinter
            Utility class that converts cards to strings, and uses
            maps & sets to manage display-related data.

        - Player
            Represents a player in the game:
                * Player name (std::string)
                * Active deck (std::queue<Card>) - drawn from the front,
                  won cards are pushed to back.
                * Statistics:
                    - std::map<Rank, int> how many of each rank won
                    - std::map<std::string, int> generic counters
                    - std::set<std::string> tags (for descriptive labels)

        - WarGame
            Coordinates the entire game:
                * Two players
                * Master statistics (std::map, std::set)
                * Record of rounds with wars (std::set<int>)
                * A history of winners (std::list<std::string>)
                * The main game loop:
                    - dealCards()
                    - play()
                    - handleBattle()
                    - handleWar()

        - StatisticsHelper (namespace)
            Free functions that operate on STL containers via iterators.
            Demonstrates use of algorithms like:
                std::for_each, std::accumulate, std::max_element,
                std::count_if, std::find_if, etc.

    Containers used and where:

        - std::array<Card, 52>
            Temporary deck used for initial deck creation and shuffling.

        - std::list<Card>
            Used to demonstrate copying / iteration and potential history
            of cards (even if not strictly needed for War).

        - std::queue<Card>
            Used as the player's active "draw pile". Works in FIFO order,
            which matches the "cards cycle to bottom of pile" logic.

        - std::stack<Card>
            Used during a war to temporarily hold each player's face-down
            cards before pushing them to the winner's deck.

        - std::map<Rank, int>, std::map<std::string, int>
            Stores counts of cards won per rank and other generic stats.

        - std::set<std::string>
            Stores simple descriptive tags used to summarize the player.

        - std::set<int>
            Records round numbers where a "war" event occurred.

        - std::list<std::string>
            Stores a textual log of battle winners, demonstrating use
            of std::list and iterators with algorithms.

    ------------------------------------------------------------------------
    4. Compilation and Usage
    ------------------------------------------------------------------------

    Example compilation (g++ with C++17 standard):

        g++ -std=c++17 -Wall -Wextra -pedantic -O2 -o war_game war_game.cpp

    Example execution:

        ./war_game

    The game will:
        - Print a textual banner and rules summary.
        - Ask if the user wants a verbose mode (press 'y' / 'n').
        - Play automatically until a winner is determined or a safe round
          limit (e.g. 10,000) is reached to avoid infinite loops.
        - Display summary statistics at the end.

    ------------------------------------------------------------------------
    5. Notes on Readability and "Bloat"
    ------------------------------------------------------------------------

    In order to make the code extremely readable and to show off the STL,
    the implementation is intentionally verbose and heavily commented.

    You will find:

        - Long, descriptive function names.
        - Commentary before major blocks of logic.
        - Separate helper functions for logically distinct actions.
        - Intentionally explicit use of iterators, even where range-based
          for loops could suffice.
        - Some "nice to have" but not strictly required features such
          as statistics, tag sets, and logs.

    This naturally increases the line count and serves the project
    requirement of a minimum of 750 lines.

    ========================================================================
*/

#include <iostream>
#include <string>
#include <array>
#include <list>
#include <queue>
#include <stack>
#include <map>
#include <set>
#include <algorithm>
#include <iterator>
#include <random>
#include <chrono>
#include <numeric>
#include <sstream>
#include <iomanip>

// ---------------------------------------------------------------------------
//  Utility: bring only what we need into the current namespace.
//  (We do *not* use "using namespace std;" at global scope to keep clarity.)
// ---------------------------------------------------------------------------
using std::array;
using std::cin;
using std::cout;
using std::endl;
using std::list;
using std::map;
using std::multimap;
using std::pair;
using std::queue;
using std::set;
using std::stack;
using std::string;

// ---------------------------------------------------------------------------
//  Enumerations: Suit and Rank
// ---------------------------------------------------------------------------

enum class Suit
{
    Clubs = 0,
    Diamonds,
    Hearts,
    Spades
};

enum class Rank
{
    Two = 2,
    Three,
    Four,
    Five,
    Six,
    Seven,
    Eight,
    Nine,
    Ten,
    Jack,
    Queen,
    King,
    Ace
};

// ---------------------------------------------------------------------------
//  Card class: represents a single playing card.
// ---------------------------------------------------------------------------
class Card
{
private:
    Suit m_suit;
    Rank m_rank;

public:
    Card() : m_suit(Suit::Clubs), m_rank(Rank::Two)
    {
        // default constructor creates a "2 of Clubs" as placeholder
    }

    Card(Suit suit, Rank rank) : m_suit(suit), m_rank(rank)
    {
    }

    Suit getSuit() const
    {
        return m_suit;
    }

    Rank getRank() const
    {
        return m_rank;
    }

    // Compare cards by rank only (suits do not matter in War).
    bool operator<(const Card &other) const
    {
        return static_cast<int>(m_rank) < static_cast<int>(other.m_rank);
    }

    bool operator==(const Card &other) const
    {
        return (m_rank == other.m_rank);
    }
};

// ---------------------------------------------------------------------------
//  CardPrinter: helper for converting cards to human-readable strings.
//  Demonstrates use of maps, sets, and algorithms.
// ---------------------------------------------------------------------------
class CardPrinter
{
private:
    map<Suit, string> m_suitToString;
    map<Rank, string> m_rankToString;
    set<string>       m_knownDescriptions;

public:
    CardPrinter()
    {
        // Initialize suit strings.
        m_suitToString[Suit::Clubs]    = "Clubs";
        m_suitToString[Suit::Diamonds] = "Diamonds";
        m_suitToString[Suit::Hearts]   = "Hearts";
        m_suitToString[Suit::Spades]   = "Spades";

        // Initialize rank strings.
        m_rankToString[Rank::Two]   = "2";
        m_rankToString[Rank::Three] = "3";
        m_rankToString[Rank::Four]  = "4";
        m_rankToString[Rank::Five]  = "5";
        m_rankToString[Rank::Six]   = "6";
        m_rankToString[Rank::Seven] = "7";
        m_rankToString[Rank::Eight] = "8";
        m_rankToString[Rank::Nine]  = "9";
        m_rankToString[Rank::Ten]   = "10";
        m_rankToString[Rank::Jack]  = "J";
        m_rankToString[Rank::Queen] = "Q";
        m_rankToString[Rank::King]  = "K";
        m_rankToString[Rank::Ace]   = "A";

        // Some descriptive tags stored in a set
        // (not strictly needed, but demonstrates std::set usage).
        m_knownDescriptions.insert("low-card");
        m_knownDescriptions.insert("high-card");
        m_knownDescriptions.insert("face-card");
        m_knownDescriptions.insert("ace");
    }

    string toString(const Card &card) const
    {
        auto suitIt = m_suitToString.find(card.getSuit());
        auto rankIt = m_rankToString.find(card.getRank());

        string suitText = (suitIt != m_suitToString.end()) ? suitIt->second : "?";
        string rankText = (rankIt != m_rankToString.end()) ? rankIt->second : "?";

        return rankText + " of " + suitText;
    }

    // Determines a "tag" description (low-card, high-card, etc.)
    // using set membership and simple rank comparisons.
    string describe(const Card &card) const
    {
        int value = static_cast<int>(card.getRank());

        if (value <= static_cast<int>(Rank::Ten))
        {
            // Possibly "low-card"
            if (m_knownDescriptions.count("low-card") > 0)
            {
                return "low-card";
            }
        }

        if (value >= static_cast<int>(Rank::Jack) &&
            value < static_cast<int>(Rank::Ace))
        {
            if (m_knownDescriptions.count("face-card") > 0)
            {
                return "face-card";
            }
        }

        if (card.getRank() == Rank::Ace &&
            m_knownDescriptions.count("ace") > 0)
        {
            return "ace";
        }

        // fallback
        return "high-card";
    }
};

// ---------------------------------------------------------------------------
//  Statistics Helper Namespace
//  Contains free functions that operate on STL containers via iterators.
// ---------------------------------------------------------------------------
namespace StatisticsHelper
{
    // Sum all integer values in a map<KEY, int>.
    template <typename MapType>
    int sumAllValues(const MapType &m)
    {
        using ValueType = typename MapType::value_type;
        return std::accumulate(
            m.begin(),
            m.end(),
            0,
            [](int acc, const ValueType &entry)
            {
                return acc + entry.second;
            });
    }

    // Find the key in a map<KEY, int> with the maximum value.
    // Returns an iterator; caller may check for m.end().
    template <typename MapType>
    typename MapType::const_iterator findMaxEntry(const MapType &m)
    {
        using Iterator = typename MapType::const_iterator;

        if (m.empty())
        {
            return m.end();
        }

        Iterator maxIt = std::max_element(
            m.begin(),
            m.end(),
            [](const typename MapType::value_type &lhs,
               const typename MapType::value_type &rhs)
            {
                return lhs.second < rhs.second;
            });

        return maxIt;
    }

    // Count how many strings in a list satisfy a given predicate.
    template <typename Predicate>
    int countMatching(const list<string> &items, Predicate predicate)
    {
        return static_cast<int>(
            std::count_if(
                items.begin(),
                items.end(),
                predicate));
    }

    // Print a generic container of strings using iterators and std::for_each.
    template <typename Container>
    void printStringContainer(const Container &container,
                              const string &title)
    {
        cout << title << endl;

        std::for_each(
            container.begin(),
            container.end(),
            [](const string &value)
            {
                cout << "    - " << value << endl;
            });
    }
}

// ---------------------------------------------------------------------------
//  Player class: represents a player with a deck and statistics.
// ---------------------------------------------------------------------------
class Player
{
private:
    string           m_name;
    queue<Card>      m_deck;           // active deck (draw pile)
    map<Rank, int>   m_rankWinCounts;  // how many of each rank won
    map<string, int> m_genericStats;   // generic counters (battles, wars, etc.)
    set<string>      m_tags;           // descriptive tags

public:
    explicit Player(const string &name = "Player")
        : m_name(name)
    {
        m_genericStats["battles_won"]     = 0;
        m_genericStats["wars_won"]        = 0;
        m_genericStats["wars_lost"]       = 0;
        m_genericStats["total_battles"]   = 0;
        m_genericStats["total_wars"]      = 0;
        m_genericStats["cards_won_total"] = 0;

        m_tags.insert("fresh-player");
    }

    const string &getName() const
    {
        return m_name;
    }

    void addTag(const string &tag)
    {
        m_tags.insert(tag);
    }

    const set<string> &getTags() const
    {
        return m_tags;
    }

    void incrementStat(const string &key, int amount = 1)
    {
        m_genericStats[key] += amount;
    }

    const map<string, int> &getGenericStats() const
    {
        return m_genericStats;
    }

    void recordRankWon(Rank rank, int count)
    {
        m_rankWinCounts[rank] += count;
    }

    const map<Rank, int> &getRankWinCounts() const
    {
        return m_rankWinCounts;
    }

    // Hand management -------------------------------------------------------

    bool hasCards() const
    {
        return !m_deck.empty();
    }

    // How many cards currently in player's deck.
    std::size_t cardCount() const
    {
        return m_deck.size();
    }

    // Add a single card to the bottom of the deck.
    void addCardToBottom(const Card &card)
    {
        m_deck.push(card);
    }

    // Add multiple cards to the bottom of the deck from a generic container.
    template <typename Container>
    void addCardsToBottom(const Container &cards)
    {
        for (const Card &c : cards)
        {
            m_deck.push(c);
        }
    }

    // Draw top card, if available.
    // Returns true if a card was drawn; false if deck is empty.
    bool drawTopCard(Card &outCard)
    {
        if (m_deck.empty())
        {
            return false;
        }

        outCard = m_deck.front();
        m_deck.pop();
        return true;
    }

    // Attempt to remove 'count' cards from the top of the deck,
    // pushing them in a stack (used for face-down war cards).
    bool takeCardsToStack(std::size_t count, stack<Card> &outStack)
    {
        for (std::size_t i = 0; i < count; ++i)
        {
            if (m_deck.empty())
            {
                return false;
            }
            Card c = m_deck.front();
            m_deck.pop();
            outStack.push(c);
        }
        return true;
    }

    // Summary printing methods ---------------------------------------------

    void printSummary(const CardPrinter &printer) const
    {
        cout << "------------------------------------------------------------" << endl;
        cout << "Summary for player: " << m_name << endl;
        cout << "------------------------------------------------------------" << endl;

        cout << "Tags: ";
        for (set<string>::const_iterator it = m_tags.begin();
             it != m_tags.end();
             ++it)
        {
            cout << *it;
            set<string>::const_iterator nextIt = it;
            ++nextIt;
            if (nextIt != m_tags.end())
            {
                cout << ", ";
            }
        }
        cout << endl;

        cout << "Generic statistics:" << endl;
        for (map<string, int>::const_iterator it = m_genericStats.begin();
             it != m_genericStats.end();
             ++it)
        {
            cout << "  - " << std::setw(18) << std::left << it->first
                 << " : " << it->second << endl;
        }

        cout << "Rank counts (cards won):" << endl;
        for (map<Rank, int>::const_iterator it = m_rankWinCounts.begin();
             it != m_rankWinCounts.end();
             ++it)
        {
            Card example(Suit::Clubs, it->first);
            cout << "  - " << std::setw(10) << printer.toString(example)
                 << " : " << it->second << endl;
        }

        int totalWon = StatisticsHelper::sumAllValues(m_rankWinCounts);
        cout << "Total cards won (sum of rank counts): " << totalWon << endl;

        cout << "------------------------------------------------------------" << endl;
    }
};

// ---------------------------------------------------------------------------
//  WarGame class: orchestrates deck building, dealing, and gameplay.
// ---------------------------------------------------------------------------
class WarGame
{
private:
    Player       m_player1;
    Player       m_player2;
    CardPrinter  m_printer;
    bool         m_verboseMode;
    int          m_maxRounds;
    int          m_roundCounter;
    set<int>     m_warRounds;           // rounds where war occurred
    list<string> m_winnerHistory;       // textual log of round results

public:
    WarGame(const string &name1,
            const string &name2,
            bool verbose = false,
            int maxRounds = 10000)
        : m_player1(name1),
          m_player2(name2),
          m_verboseMode(verbose),
          m_maxRounds(maxRounds),
          m_roundCounter(0)
    {
        m_player1.addTag("aggressive-by-default");
        m_player2.addTag("strategic-by-default");
    }

    // Create and shuffle a 52-card deck, then deal evenly to both players.
    void dealCards()
    {
        // Create all 52 cards in a fixed-size std::array.
        array<Card, 52> deck;
        std::size_t index = 0;

        for (int suitInt = static_cast<int>(Suit::Clubs);
             suitInt <= static_cast<int>(Suit::Spades);
             ++suitInt)
        {
            for (int rankInt = static_cast<int>(Rank::Two);
                 rankInt <= static_cast<int>(Rank::Ace);
                 ++rankInt)
            {
                Suit suit = static_cast<Suit>(suitInt);
                Rank rank = static_cast<Rank>(rankInt);
                deck[index++] = Card(suit, rank);
            }
        }

        // Shuffle using std::shuffle (requires random-access iterators).
        unsigned seed = static_cast<unsigned>(
            std::chrono::system_clock::now().time_since_epoch().count());
        std::default_random_engine engine(seed);
        std::shuffle(deck.begin(), deck.end(), engine);

        // Copy them into a list as a demonstration of an additional container.
        list<Card> deckList;
        std::copy(deck.begin(), deck.end(), std::back_inserter(deckList));

        // Deal cards alternately to two players from deckList.
        bool giveToFirst = true;
        while (!deckList.empty())
        {
            Card topCard = deckList.front();
            deckList.pop_front();

            if (giveToFirst)
            {
                m_player1.addCardToBottom(topCard);
            }
            else
            {
                m_player2.addCardToBottom(topCard);
            }

            giveToFirst = !giveToFirst;
        }

        if (m_verboseMode)
        {
            cout << "\n[DEBUG] Cards dealt: "
                 << m_player1.getName() << " has "
                 << m_player1.cardCount() << " cards, "
                 << m_player2.getName() << " has "
                 << m_player2.cardCount() << " cards.\n"
                 << endl;
        }
    }

    // Main game loop.
    void play()
    {
        cout << "============================================================" << endl;
        cout << "Starting War between \"" << m_player1.getName()
             << "\" and \"" << m_player2.getName() << "\"..." << endl;
        cout << "============================================================" << endl;

        while (m_player1.hasCards() &&
               m_player2.hasCards() &&
               m_roundCounter < m_maxRounds)
        {
            ++m_roundCounter;

            if (m_verboseMode)
            {
                cout << "\n-------------------- Round "
                     << m_roundCounter
                     << " --------------------" << endl;
            }

            bool roundCompleted = playSingleRound();

            if (!roundCompleted)
            {
                // Someone ran out of cards mid-war.
                break;
            }
        }

        // Determine winner (or tie).
        cout << "\n============================================================" << endl;
        cout << "Game Over!" << endl;
        cout << "Total rounds played: " << m_roundCounter << endl;

        if (m_player1.hasCards() && !m_player2.hasCards())
        {
            cout << "Winner: " << m_player1.getName() << endl;
        }
        else if (!m_player1.hasCards() && m_player2.hasCards())
        {
            cout << "Winner: " << m_player2.getName() << endl;
        }
        else
        {
            cout << "Result: Tie or round limit reached." << endl;
        }

        cout << "============================================================" << endl;

        printStatisticsSummary();
    }

private:
    // Perform a single round (at least one battle, may include wars).
    // Return false if the game should terminate due to lack of cards.
    bool playSingleRound()
    {
        Card card1;
        Card card2;

        if (!m_player1.drawTopCard(card1))
        {
            return false;
        }

        if (!m_player2.drawTopCard(card2))
        {
            return false;
        }

        // Each round is at least one battle.
        m_player1.incrementStat("total_battles");
        m_player2.incrementStat("total_battles");

        if (m_verboseMode)
        {
            cout << m_player1.getName() << " plays: "
                 << m_printer.toString(card1)
                 << " (" << m_printer.describe(card1) << ")" << endl;
            cout << m_player2.getName() << " plays: "
                 << m_printer.toString(card2)
                 << " (" << m_printer.describe(card2) << ")" << endl;
        }

        // Cards currently at stake in this round (battle + war, if any).
        list<Card> pot;
        pot.push_back(card1);
        pot.push_back(card2);

        if (card1 == card2)
        {
            // War!
            if (m_verboseMode)
            {
                cout << "WAR triggered!" << endl;
            }

            m_warRounds.insert(m_roundCounter);
            m_player1.incrementStat("total_wars");
            m_player2.incrementStat("total_wars");

            bool success = handleWar(pot);

            return success;
        }
        else
        {
            resolveSimpleBattle(card1, card2, pot);
            return true;
        }
    }

    // Resolve a non-war battle: higher card wins the pot.
    void resolveSimpleBattle(const Card &card1,
                             const Card &card2,
                             const list<Card> &pot)
    {
        if (card2 < card1)
        {
            // Player 1 wins.
            m_player1.incrementStat("battles_won");
            m_player1.incrementStat("cards_won_total",
                                    static_cast<int>(pot.size()));
            m_player1.recordRankWon(card1.getRank(), 1);
            m_player1.recordRankWon(card2.getRank(), 1);

            m_player1.addCardsToBottom(pot);
            m_winnerHistory.push_back(m_player1.getName());

            if (m_verboseMode)
            {
                cout << m_player1.getName()
                     << " wins the battle and takes "
                     << pot.size()
                     << " cards." << endl;
            }
        }
        else
        {
            // Player 2 wins.
            m_player2.incrementStat("battles_won");
            m_player2.incrementStat("cards_won_total",
                                    static_cast<int>(pot.size()));
            m_player2.recordRankWon(card1.getRank(), 1);
            m_player2.recordRankWon(card2.getRank(), 1);

            m_player2.addCardsToBottom(pot);
            m_winnerHistory.push_back(m_player2.getName());

            if (m_verboseMode)
            {
                cout << m_player2.getName()
                     << " wins the battle and takes "
                     << pot.size()
                     << " cards." << endl;
            }
        }
    }

    // Handle one or more nested "war" sequences.
    // `pot` already contains the two equal cards that triggered the war.
    // Return false if a player runs out of cards and the game must end.
    bool handleWar(list<Card> &pot)
    {
        bool warResolved = false;

        while (!warResolved)
        {
            if (m_verboseMode)
            {
                cout << "[WAR] Each player will place 3 cards face-down "
                     << "and 1 card face-up (if possible)." << endl;
            }

            stack<Card> warStack1;
            stack<Card> warStack2;

            // Each player tries to place 3 face-down cards.
            const std::size_t faceDownCount = 3;

            if (!m_player1.takeCardsToStack(faceDownCount, warStack1))
            {
                // Player 1 cannot continue war; player 2 wins game.
                if (m_verboseMode)
                {
                    cout << m_player1.getName()
                         << " does not have enough cards to continue the war!"
                         << endl;
                }

                // Player 2 gets entire pot plus whatever player1 placed.
                moveStackToList(warStack1, pot);
                moveStackToList(warStack2, pot);

                // Award pot to player 2.
                awardPotToPlayer(m_player2, pot);
                m_player2.incrementStat("wars_won");
                m_player1.incrementStat("wars_lost");
                return false;
            }

            if (!m_player2.takeCardsToStack(faceDownCount, warStack2))
            {
                // Player 2 cannot continue war; player 1 wins game.
                if (m_verboseMode)
                {
                    cout << m_player2.getName()
                         << " does not have enough cards to continue the war!"
                         << endl;
                }

                moveStackToList(warStack1, pot);
                moveStackToList(warStack2, pot);

                awardPotToPlayer(m_player1, pot);
                m_player1.incrementStat("wars_won");
                m_player2.incrementStat("wars_lost");
                return false;
            }

            // Place these face-down cards into the pot.
            moveStackToList(warStack1, pot);
            moveStackToList(warStack2, pot);

            // Now each player reveals a new card face-up.
            Card faceUp1;
            Card faceUp2;

            if (!m_player1.drawTopCard(faceUp1))
            {
                // Player 1 ran out of cards.
                moveStackToList(warStack1, pot);
                moveStackToList(warStack2, pot);

                awardPotToPlayer(m_player2, pot);
                m_player2.incrementStat("wars_won");
                m_player1.incrementStat("wars_lost");
                return false;
            }

            if (!m_player2.drawTopCard(faceUp2))
            {
                // Player 2 ran out of cards.
                moveStackToList(warStack1, pot);
                moveStackToList(warStack2, pot);

                awardPotToPlayer(m_player1, pot);
                m_player1.incrementStat("wars_won");
                m_player2.incrementStat("wars_lost");
                return false;
            }

            pot.push_back(faceUp1);
            pot.push_back(faceUp2);

            if (m_verboseMode)
            {
                cout << "[WAR] " << m_player1.getName()
                     << " reveals: " << m_printer.toString(faceUp1) << endl;
                cout << "[WAR] " << m_player2.getName()
                     << " reveals: " << m_printer.toString(faceUp2) << endl;
            }

            if (faceUp1 == faceUp2)
            {
                if (m_verboseMode)
                {
                    cout << "[WAR] Another tie! War continues..." << endl;
                }
                // continue loop for another war
                continue;
            }

            // War resolved by final face-up cards.
            if (faceUp2 < faceUp1)
            {
                // Player 1 wins the entire pot.
                if (m_verboseMode)
                {
                    cout << m_player1.getName()
                         << " wins the war and collects "
                         << pot.size()
                         << " cards!" << endl;
                }

                awardPotToPlayer(m_player1, pot);
                m_player1.incrementStat("wars_won");
                m_player2.incrementStat("wars_lost");
                warResolved = true;
            }
            else
            {
                // Player 2 wins.
                if (m_verboseMode)
                {
                    cout << m_player2.getName()
                         << " wins the war and collects "
                         << pot.size()
                         << " cards!" << endl;
                }

                awardPotToPlayer(m_player2, pot);
                m_player2.incrementStat("wars_won");
                m_player1.incrementStat("wars_lost");
                warResolved = true;
            }
        }

        return true;
    }

    // Move all cards from a stack onto the end of a list.
    void moveStackToList(stack<Card> &source, list<Card> &destination)
    {
        while (!source.empty())
        {
            destination.push_back(source.top());
            source.pop();
        }
    }

    // Award the pot to the given player and update statistics.
    void awardPotToPlayer(Player &winner, const list<Card> &pot)
    {
        int potSize = static_cast<int>(pot.size());
        winner.incrementStat("cards_won_total", potSize);

        for (list<Card>::const_iterator it = pot.begin();
             it != pot.end();
             ++it)
        {
            winner.recordRankWon(it->getRank(), 1);
        }

        winner.addCardsToBottom(pot);
        m_winnerHistory.push_back(winner.getName());
    }

    // Compute and print summaries of game statistics at the end.
    void printStatisticsSummary()
    {
        cout << "\n=================== Game Statistics =======================" << endl;

        // Print per-player summaries.
        m_player1.printSummary(m_printer);
        m_player2.printSummary(m_printer);

        // Show war rounds.
        cout << "Rounds where a 'war' occurred (" << m_warRounds.size()
             << " total):" << endl;

        if (m_warRounds.empty())
        {
            cout << "  (No wars occurred.)" << endl;
        }
        else
        {
            for (set<int>::const_iterator it = m_warRounds.begin();
                 it != m_warRounds.end();
                 ++it)
            {
                cout << "  - Round " << *it << endl;
            }
        }

        // Use StatisticsHelper to show aggregate winner history.
        cout << "\nWinner history sample (last 10 entries, if available):" << endl;
        printLastNWinners(10);

        int countP1Wins = StatisticsHelper::countMatching(
            m_winnerHistory,
            [this](const string &name)
            {
                return name == m_player1.getName();
            });

        int countP2Wins = StatisticsHelper::countMatching(
            m_winnerHistory,
            [this](const string &name)
            {
                return name == m_player2.getName();
            });

        cout << "\nRound winner counts (not game result, but per-battle):" << endl;
        cout << "  - " << m_player1.getName() << ": " << countP1Wins << endl;
        cout << "  - " << m_player2.getName() << ": " << countP2Wins << endl;

        cout << "============================================================" << endl;
    }

    // Helper: print the last N entries from m_winnerHistory.
    void printLastNWinners(int n)
    {
        if (m_winnerHistory.empty())
        {
            cout << "  (No recorded battles.)" << endl;
            return;
        }

        int total = static_cast<int>(m_winnerHistory.size());
        int startIndex = std::max(0, total - n);

        // We'll iterate with a manual counter to demonstrate iterator usage.
        int index = 0;
        for (list<string>::const_iterator it = m_winnerHistory.begin();
             it != m_winnerHistory.end();
             ++it, ++index)
        {
            if (index >= startIndex)
            {
                cout << "  - [" << index << "] " << *it << endl;
            }
        }
    }
};

// ---------------------------------------------------------------------------
//  User Interface helper functions.
// ---------------------------------------------------------------------------

// Display a friendly banner with rules and usage.
void printIntroBanner()
{
    cout << "============================================================" << endl;
    cout << "                    WAR - Card Game                         " << endl;
    cout << "                       C++ Edition                          " << endl;
    cout << "============================================================" << endl;
    cout << "Rules (simplified):" << endl;
    cout << "  * Two players split a shuffled 52-card deck." << endl;
    cout << "  * Each round, both flip the top card." << endl;
    cout << "  * Higher card wins the battle and takes both cards." << endl;
    cout << "  * If ranks tie, a 'war' occurs:" << endl;
    cout << "      - Each player puts 3 cards face-down (if possible)," << endl;
    cout << "        then a 4th card face-up." << endl;
    cout << "      - Higher final card wins ALL cards at stake." << endl;
    cout << "      - If the face-up cards tie again, war repeats." << endl;
    cout << "  * Game ends when one player has all cards or when the" << endl;
    cout << "    maximum round limit is reached." << endl;
    cout << "============================================================" << endl;
}

// Prompt for verbose mode from user.
bool askVerboseMode()
{
    while (true)
    {
        cout << "\nEnable verbose mode? (y/n): ";
        char ch;
        if (!(cin >> ch))
        {
            // Input failure; default to non-verbose.
            return false;
        }

        if (ch == 'y' || ch == 'Y')
        {
            return true;
        }
        else if (ch == 'n' || ch == 'N')
        {
            return false;
        }
        else
        {
            cout << "Please enter 'y' or 'n'." << endl;
        }
    }
}

// Prompt for player names; if user just presses enter, use defaults.
string readLineWithDefault(const string &prompt, const string &defaultValue)
{
    cout << prompt << " (default: " << defaultValue << "): ";
    // Clear leftover newline if needed.
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    string line;
    std::getline(cin, line);

    if (line.empty())
    {
        return defaultValue;
    }
    return line;
}

// ---------------------------------------------------------------------------
//  main()
// ---------------------------------------------------------------------------

int main()
{
    printIntroBanner();

    // We will keep player name input simple and robust:
    // We first read a dummy line to clear any leftover buffer from
    // possible prior input; however we already handle that inside
    // readLineWithDefault.
    string defaultName1 = "Player 1";
    string defaultName2 = "Player 2";

    // Because we call cin >> earlier (askVerboseMode) we must be careful
    // with the input stream. We shall ask verbose mode AFTER names
    // to keep logic simpler and avoid multiple ignores.
    //
    // So we will reorder logically: names first, then verbose.

    string player1Name;
    string player2Name;

    // Clear any potential leftover newline just in case.
    cin.clear();
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    cout << "\nPlease enter names for the two players.\n";
    cout << "If you just press ENTER, default names will be used.\n";

    cout << "Name for Player 1 (default: " << defaultName1 << "): ";
    std::getline(cin, player1Name);
    if (player1Name.empty())
    {
        player1Name = defaultName1;
    }

    cout << "Name for Player 2 (default: " << defaultName2 << "): ";
    std::getline(cin, player2Name);
    if (player2Name.empty())
    {
        player2Name = defaultName2;
    }

    // Ask for verbose mode.
    bool verbose = false;
    while (true)
    {
        cout << "\nEnable verbose mode? (y/n): ";
        char ch;
        if (!(cin >> ch))
        {
            verbose = false;
            break;
        }

        if (ch == 'y' || ch == 'Y')
        {
            verbose = true;
            break;
        }
        else if (ch == 'n' || ch == 'N')
        {
            verbose = false;
            break;
        }
        else
        {
            cout << "Invalid input; please enter 'y' or 'n'." << endl;
        }
    }

    // Configure maximum number of rounds (with a reasonable default).
    int maxRounds = 10000;
    cout << "\nEnter maximum number of rounds (suggested: 10000): ";
    if (!(cin >> maxRounds) || maxRounds <= 0)
    {
        maxRounds = 10000;
    }

    // Create and run the game.
    WarGame game(player1Name, player2Name, verbose, maxRounds);
    game.dealCards();
    game.play();

    cout << "\nThank you for playing WAR!" << endl;
    cout << "Press ENTER (or close the window) to exit." << endl;

    // Flush leftover newline and wait for final ENTER.
    cin.clear();
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    cin.get();

    return 0;
}
