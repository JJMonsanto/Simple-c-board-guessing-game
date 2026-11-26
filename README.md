# Simple C Board Guessing Game (Four Parallel Arrays)

A modular C console application that simulates a 36-number board guessing game (Figure 8-46, Project 47). Built to demonstrate **parallel array coordination**, multi-tier payoff rules, cumulative balance risk validation, and structured functional decomposition.

---

## Specification Checklist (Project 47)

| Requirement | Implementation Function | Key Mechanism | Status |
| :--- | :--- | :--- | :---: |
| **Game Board (1 to 36)** | `main` / `calculatePayoff` | `(rand() % 36) + 1` mapped across Rows (`L/M/H`) and Columns (`F/C/R`) |Done |
| **Up to 5 Guesses / Turn** | `getGuessCount` | Bounded `1..5` per round (`#define MAX_GUESSES 5`) |Done |
| **Four Parallel Arrays** | `main` | `guessType[5]`, `chosenNum[5]`, `riskAmount[5]`, `wonLoss[5]` |Done |
| **Nine Guess Types** | `calculatePayoff` | `O/E` (1x), `L/M/H` (2x), `F/C/R` (2x), `N` (36x) |Done |
| **Cumulative Balance Guard** | `collectGuesses` | Tracks `remainingBalance = balance - risk` across all guesses in a turn |Done |
| **Formatted Summary Table** | `printTurnSummary` | Aligned columns with blank `Number` cells when type != `'N'` and `%+5d` signs |Done |
| **Play-Again & Zero-Out Loop** | `main` | Continues while `(playAgain == 'Y' \|\| playAgain == 'y') && balance > 0` |Done |

---

## Architectural Pipeline

```text
                                      [ main(void) ]
                                            |
                  +-------------------------+-------------------------+
                  |                                                   |
                  v                                                   v
      [ Setup Starting Balance ]                         [ Round Loop: while Y & >0 ]
                                                                      |
         +--------------------+--------------------+------------------+------------------+
         |                    |                    |                  |                  |
         v                    v                    v                  v                  v
  [ printMenu ]       [ getGuessCount ]   [ collectGuesses ]  [ evaluateTurn ]  [ printTurnSummary ]
  (9 choices)          (1..5 guesses)     (4 parallel arrays   (calls            (prints aligned
                                           & balance guard)     calculatePayoff)  round receipt)
```

---

## Why We Structured It This Way (The Gauntlet Walkthrough & Q&A)

This section answers the exact "why" questions behind every design choice and function in the program, structured like an interactive code defense gauntlet.

### 1. Why Four Separate Arrays Instead of One? (Parallel Arrays)
In C, a single array can only hold elements of **one data type**. Because each guess has a letter code (`char`) alongside three integers (the chosen number, the points risked, and the points won or lost), we use **four parallel arrays** of size `5`:

```text
Index (i):          0        1        2        3        4      (Guess i + 1)
guessType[i]:     [ 'L' ]  [ 'H' ]  [ 'N' ]  [ 'O' ]  [ 'N' ]  (char: choice)
chosenNum[i]:     [  0  ]  [  0  ]  [ 18  ]  [  0  ]  [ 20  ]  (int: number if 'N')
riskAmount[i]:    [ 20  ]  [ 15  ]  [ 20  ]  [ 120 ]  [ 10  ]  (int: points risked)
wonLoss[i]:       [ -20 ]  [ +30 ]  [ -20 ]  [+120 ]  [ -10 ]  (int: turn outcome)
```

* **How they stay synchronized:** Every array shares the exact same loop index `i`. Slot `i` across all four arrays belongs to **Guess `i + 1`**.

### 2. Why `(rand() % 36) + 1` Generates `1` to `36`
* `rand() % 36` divides by `36` and takes the remainder. Just like a C array of size `36`, C starts remainders at `0`, giving **`0` to `35`**.
* Adding **`+ 1`** shifts every possible outcome up by one notch so `0` becomes `1` and `35` becomes `36` (**`1` to `36`**).

### 3. How the Board Columns (`F`, `C`, `R`) Work Without 36 `if` Statements
Look at Figure 8-46's three vertical columns (`1` to `36`, arranged 3 numbers per row):

```text
LEFT ('F')     CENTER ('C')     RIGHT ('R')
    01              02              03
    04              05              06
    07              08              09
   ...             ...             ...
    34              35              36
```

Instead of writing `if (secretNum == 1 || secretNum == 4 || secretNum == 7 ...)`, look at the remainder when you divide each column by `3`:
* **Right Column (`3, 6, 9, ..., 36`):** Every number is evenly divisible by 3 -> **`secretNum % 3 == 0`**.
* **Left Column (`1, 4, 7, ..., 34`):** Every number is 1 past a multiple of 3 -> **`secretNum % 3 == 1`**.
* **Center Column (`2, 5, 8, ..., 35`):** Every number is 2 past a multiple of 3 -> **`secretNum % 3 == 2`**.

One single `% 3` check replaces twelve `||` checks per column.

### 4. Why `collectGuesses` Uses `remainingBalance` Instead of `balance`
The textbook rule states: *"At no time are the points risked more than the player's current balance. Any combinations of guesses are allowed on a round as long as the total does not exceed the player's balance."*
* If a player starts with `500` points and risks `300` on Guess 1, they only have **`200` points left** to risk across Guesses 2 through 5.
* Inside `collectGuesses`, `remainingBalance` starts at `balance` and subtracts each `risk` immediately (`remainingBalance = remainingBalance - risk;`). That prevents the player from risking `500` five times in a single round before the wheel even spins.

### 5. Why `print` Functions Are `void` While `evaluateTurn` and `calculatePayoff` Are `int`
* **Read the verb:**
  * `printMenu` and `printTurnSummary` only display text on the screen and hand no number back to `main`, so their return type is **`void`**.
  * `calculatePayoff` computes and hands back the points won or lost for a single guess (`return risk * multiplier;` or `return -risk;`), so its return type is **`int`**.
  * `evaluateTurn` fills the `wonLoss[]` array and returns the net points won or lost across the whole round (`return turnNet;`) so `main` can update `balance = previousBalance + turnNet;`.

### 6. Why `scanf(" %c", &choice)` Has a Leading Space Before `%c`
When you type a number (like `5` for the number of guesses) and press `Enter`, the newline character (`'\n'`) stays left behind in the input buffer.
* Writing `"%c"` with no space reads that leftover `'\n'` as an empty character instead of waiting for your letter.
* Writing **`" %c"`** (with a leading space) tells `scanf` to skip any leftover spaces or `Enter` presses and wait for the actual letter (`O, E, L, M, H, F, C, R, N`).

---

## Compilation & Execution

### Using GCC (MinGW / Code::Blocks / Linux / macOS):
```bash
gcc -Wall -Wextra -Werror Simple-c-board-guessing-game.c -o guessing_game
./guessing_game
```

### Sample Interactive Output (Matching Textbook Page 445):
```text
How many points would you like? 2000

Guesses Choices
O   Odd
E   Even
L   Low
M   Med
H   High
F   Left
C   Center
R   Right
N   Number

How many guesses would you like? 5

Guess 1 :
Enter your choice? L
Points at risk? 20

Guess 2 :
Enter your choice? H
Points at risk? 15

Guess 3 :
Enter your choice? N
Enter your number: 18
Points at risk? 20

Guess 4 :
Enter your choice? O
Points at risk? 120

Guess 5 :
Enter your choice? N
Enter your number: 20
Points at risk? 10

My number is: 31

Previous Points: 2000
Guess   Type    Number   Amount   Won/Loss
  1      L                  20       -20
  2      H                  15       +30
  3      N         18       20       -20
  4      O                 120      +120
  5      N         20       10       -10

You won 100 points in this turn.
Your new balance is : 2100 points
Do you want to play again (Y or N)? N
```

---

## Static Safety Audit
Scanned using static analysis security scanner:
- Unsafe unbounded calls (`gets`, bare `scanf("%s")`): **0 findings**
- Array bounds enforcement: `getGuessCount` clamps count strictly to `1..MAX_GUESSES (5)`.
- Cumulative wager validation: `remainingBalance` prevents over-betting across multi-guess rounds.
