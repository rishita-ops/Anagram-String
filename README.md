# DSA — Anagram Checker

A focused C++ implementation that determines whether two strings are **anagrams** of each other using a **sort-and-compare** strategy. An anagram is one of the most common string problems in DSA interviews — it tests understanding of character frequency, string manipulation, and the trade-off between algorithmic approaches. The solution here is clean, readable, and correct, with a well-placed early exit before the sorting step.

---

## Problem Statement

Given two strings, determine if one is an anagram of the other. Two strings are anagrams if they contain **exactly the same characters in the same frequencies**, regardless of order.

**Example Input:**
```
Enter First Strings  : cinema
Enter Second Strings : iceman
```

**Example Output:**
```
Anagram
```

---

**Example Input:**
```
Enter First Strings  : hello
Enter Second Strings : world
```

**Example Output:**
```
Not Anagram
```

---

## The Code

```cpp
#include <bits/stdc++.h>
using namespace std;

int main()
{
    string s1, s2;
    cout << "Enter First Strings : ";
    cin >> s1;
    cout << "Enter Second Strings : ";
    cin >> s2;

    if (s1.length() != s2.length())
    {
        cout << "Not Anagram";
        return 0;
    }

    sort(s1.begin(), s1.end());
    sort(s2.begin(), s2.end());

    if (s1 == s2)
    {
        cout << "Anagram";
    }
    else
    {
        cout << "Not Anagram";
    }
}
```

---

## How It Works

The approach rests on one simple observation: **if two strings are anagrams, sorting both alphabetically produces the same string.** The algorithm has three stages:

1. **Length check** — If `s1` and `s2` have different lengths, they cannot be anagrams. Return immediately without sorting — this avoids unnecessary O(n log n) work on inputs that can be rejected in O(1).
2. **Sort both strings** — `std::sort` rearranges characters in place in ascending ASCII order.
3. **Compare** — If the sorted strings are identical, the originals were anagrams.

---

## The Early Exit — Why the Length Check Comes First

The length check `if (s1.length() != s2.length())` is placed **before** the sort calls — deliberately. Two strings of different lengths can never be anagrams (one would have a character with no counterpart), so there is no reason to pay the sorting cost. This is a classic **guard clause** pattern: reject the impossible case early and cheaply.

```
"cinema"  → length 6
"icemaan" → length 7  → lengths differ → Not Anagram immediately, no sort needed ✅
```

In practice this saves significant time when processing a large batch of string pairs.

---

## Algorithm (Pseudocode)

```
read s1, s2

if length(s1) != length(s2):
    print "Not Anagram"
    exit

sort(s1)
sort(s2)

if s1 == s2:
    print "Anagram"
else:
    print "Not Anagram"
```

---

## Dry Run

**Input:** `s1 = "listen"`, `s2 = "silent"`

**Step 1 — Length check:**
```
len("listen") = 6
len("silent") = 6  → equal, proceed
```

**Step 2 — Sort both strings:**
```
"listen" → sorted → "eilnst"
"silent" → sorted → "eilnst"
```

**Step 3 — Compare:**
```
"eilnst" == "eilnst" → ✅ Anagram
```

---

**Input:** `s1 = "hello"`, `s2 = "world"`

**Step 1 — Length check:**
```
len("hello") = 5
len("world") = 5  → equal, proceed
```

**Step 2 — Sort both strings:**
```
"hello" → sorted → "ehllo"
"world" → sorted → "dlorw"
```

**Step 3 — Compare:**
```
"ehllo" != "dlorw" → ❌ Not Anagram
```

---

## Complexity Analysis

| Metric | Complexity |
|--------|------------|
| Time   | **O(n log n)** — dominated by sorting both strings of length `n` |
| Space  | **O(1)** extra — `std::sort` sorts in place; no auxiliary arrays needed |

> **Early exit case:** If lengths differ, the check is O(1) — constant time regardless of string length. This makes the best case significantly faster than the worst case.

---

## Two Approaches — Sort vs Frequency Array

The sort-and-compare approach is clean and correct. A frequency array approach trades the log factor for a linear scan, at the cost of a small auxiliary array:

### Approach 1 — Sort and Compare (this implementation)

```cpp
sort(s1.begin(), s1.end());
sort(s2.begin(), s2.end());
return s1 == s2;
```

| Time | Space | Modifies input? |
|------|-------|-----------------|
| O(n log n) | O(1) | ✅ Yes — original strings are sorted |

---

### Approach 2 — Frequency Array (optimal)

```cpp
int freq[26] = {0};
for (char c : s1) freq[c - 'a']++;
for (char c : s2) freq[c - 'a']--;
for (int i = 0; i < 26; i++)
    if (freq[i] != 0) return false;
return true;
```

| Time | Space | Modifies input? |
|------|-------|-----------------|
| O(n) | O(1) — fixed array of 26 | ❌ No |

The frequency array approach is faster and preserves the original strings — the preferred choice in most interview settings. The sort approach is more intuitive and easier to reason about at a glance.

---

## Known Anagram Pairs

| String 1     | String 2     | Anagram? |
|--------------|--------------|----------|
| `cinema`     | `iceman`     | ✅ Yes   |
| `listen`     | `silent`     | ✅ Yes   |
| `triangle`   | `integral`   | ✅ Yes   |
| `dusty`      | `study`      | ✅ Yes   |
| `hello`      | `world`      | ❌ No    |
| `rat`        | `car`        | ❌ No    |
| `abc`        | `ab`         | ❌ No (length mismatch) |

---

## Edge Cases

| Scenario | Behavior |
|----------|----------|
| Same string (`"abc"`, `"abc"`) | Sorted forms are identical → `Anagram` ✅ |
| Empty strings (`""`, `""`) | Lengths match (both 0), sorted forms match → `Anagram`. Mathematically valid |
| Single characters (`"a"`, `"a"`) | `Anagram` ✅ |
| Single characters (`"a"`, `"b"`) | `Not Anagram` ✅ |
| Different lengths | Early exit → `Not Anagram` ✅ |
| Repeated characters (`"aab"`, `"baa"`) | Sorted: `"aab"` == `"aab"` → `Anagram` ✅ |

---

## Important Limitations

### 1 — Case Sensitivity

The code performs a **case-sensitive comparison**. `'A'` and `'a'` have different ASCII values and will not match after sorting:

```
s1 = "Cinema"  →  sorted: "Caeimn"
s2 = "iceman"  →  sorted: "aceimn"
"Caeimn" != "aceimn"  →  Not Anagram ⚠️  (but should be Anagram)
```

**Fix:** Convert both strings to lowercase before sorting:
```cpp
transform(s1.begin(), s1.end(), s1.begin(), ::tolower);
transform(s2.begin(), s2.end(), s2.begin(), ::tolower);
```

---

### 2 — Single-Word Input Only (`cin`)

`cin >> s1` reads input up to the first whitespace. Phrases like `"a gentleman"` and `"elegant man"` are classic anagram pairs but cannot be handled by the current implementation — only the first word would be read.

**Fix:** Use `getline` and strip spaces before comparing:
```cpp
getline(cin, s1);
getline(cin, s2);
s1.erase(remove(s1.begin(), s1.end(), ' '), s1.end());
s2.erase(remove(s2.begin(), s2.end(), ' '), s2.end());
```

---

### 3 — `sort` Modifies the Original Strings

`std::sort` rearranges `s1` and `s2` in place. If the original strings are needed after the check (e.g., to print them), they must be copied before sorting:

```cpp
string sorted1 = s1, sorted2 = s2;
sort(sorted1.begin(), sorted1.end());
sort(sorted2.begin(), sorted2.end());
```

---

## Repository Structure

```
DSA-Anagram/
│
├── anagram.cpp       # Main C++ implementation
└── README.md         # Project documentation
```

---

## How to Compile and Run

**Prerequisites:** GCC / G++

```bash
# Clone the repository
git clone https://github.com/rishita-ops/DSA-Anagram.git
cd DSA-Anagram

# Compile
g++ anagram.cpp -o anagram

# Run
./anagram
```

**On Windows:**
```bash
g++ anagram.cpp -o anagram.exe
anagram.exe
```

---

## Key Concepts Covered

- **Anagram definition** — same characters, same frequencies, any order
- **Sort-and-compare strategy** — reducing anagram detection to a string equality check
- **Early exit / guard clause** — rejecting impossible inputs before expensive operations
- **`std::sort` on strings** — sorting a `std::string` in place using iterators
- **Case sensitivity** — understanding why `'A' != 'a'` after ASCII-based sorting
- **Sort vs frequency array trade-off** — O(n log n) readability vs O(n) optimality
- **`cin` vs `getline`** — single-word vs full-phrase input handling

---

## Why This Problem Matters in DSA

| Problem / Concept | Connection |
|-------------------|------------|
| LeetCode #242 (Valid Anagram) | This exact problem — frequency array is the expected optimal solution |
| LeetCode #49 (Group Anagrams) | Groups a list of strings by anagram class — uses sorted string as hash key, directly extending this approach |
| LeetCode #438 (Find All Anagrams in a String) | Sliding window variant — find all anagram substrings of length `p` in `s` |
| LeetCode #567 (Permutation in String) | Checks if any permutation (anagram) of `s1` exists as a substring in `s2` |
| Frequency arrays | The O(n) approach here generalizes to any character-counting problem |
| Hashing strings | The sorted string itself serves as a canonical hash key for grouping anagrams |

The anagram problem is a template problem for the broader class of **character frequency** problems. Once you understand it deeply — both approaches, their trade-offs, and the edge cases — the sliding window anagram variants and grouping problems follow naturally.

---

## Contributing

Contributions are welcome. Consider adding:
- A **frequency array version** (O(n)) for comparison
- **Case-insensitive** support using `tolower`
- **Phrase anagram** support using `getline` with space removal
- Implementations in Python, Java, or JavaScript

```bash
git checkout -b feature/your-feature
git commit -m "Add: your feature description"
git push origin feature/your-feature
# Then open a Pull Request
```

---

## License

This project is open-source and available under the [MIT License](LICENSE).

---

*Part of a structured DSA practice series — fundamentals, done right.*
