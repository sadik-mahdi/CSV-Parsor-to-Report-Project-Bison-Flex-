# Student Record CSV Parser
### Built with Flex + Bison | Compiler Design Course Project

A complete CSV file parser that reads student records, validates data,
and provides interactive reports — all powered by **Flex** (lexer) and
**Bison** (parser).

---

## 📁 Project Structure

```
csvparser/
├── lexer.l              ← Flex: tokenizes CSV into tokens
├── parser.y             ← Bison: grammar rules + validation
├── student.h / .c       ← Record storage + reporting functions
├── main.c               ← Entry point + interactive menu
├── Makefile             ← Build automation
└── data/
    ├── students.csv         ← 15 sample student records
    └── students_errors.csv  ← File with bad rows (tests error handling)
```

---

## 🛠 How to Build

```bash
# Install tools
sudo apt-get install flex bison gcc make

# Build
make
```

The Makefile runs automatically:
1. `bison -d parser.y`  → `parser.tab.c` + `parser.tab.h`
2. `flex lexer.l`       → `lex.yy.c`
3. `gcc ...`            → `./csvparser`

---

## 🚀 How to Run

### Interactive menu (recommended for demo)
```bash
./csvparser data/students.csv
```
Launches a menu where you can choose what to display.

### Command-line flags
```bash
./csvparser data/students.csv --all          # All records + summary + topper
./csvparser data/students.csv --summary      # Statistics only
./csvparser data/students.csv --grade A      # Filter: only grade-A students
./csvparser data/students.csv --grade B      # Filter: only grade-B students
```

### Run all tests
```bash
make test
```

---

## 📋 Input File Format

The CSV file must follow this format:

```
name, age, grade, marks
Alice Rahman, 20, A, 92.5
Bob Hossain, 21, B, 75.0
Carol Islam, 19, A, 88.0
```

### Field Rules
| Field   | Type   | Valid Values          |
|---------|--------|-----------------------|
| name    | string | Any name (with spaces)|
| age     | int    | 15 – 99               |
| grade   | string | A, B, C, D, or F      |
| marks   | float  | 0.0 – 100.0           |

### Supported variations
- Quoted names: `"Alice Rahman"` works too
- Integer marks: `90` works the same as `90.0`
- Header line is optional
- Bad rows are **skipped with an error message** — parsing continues

---

## 🖥 Sample Output

### All records (`--all`)
```
+----------------------+-----+-------+--------+
| Name                 | Age | Grade | Marks  |
+----------------------+-----+-------+--------+
| Alice Rahman         | 20  | A     | 92.50  |
| Bob Hossain          | 21  | B     | 75.00  |
| Carol Islam          | 19  | A     | 88.00  |
...
+----------------------+-----+-------+--------+
  Total records: 15
```

### Summary (`--summary`)
```
  ╔══════════════════════════════╗
  ║        SUMMARY REPORT        ║
  ╠══════════════════════════════╣
  ║  Total Students : 15        ║
  ║  Average Marks  : 72.60     ║
  ║  Highest Marks  : 95.50     ║
  ║  Lowest Marks   : 32.00     ║
  ╠══════════════════════════════╣
  ║  Grade A : 5     Grade B : 4 ║
  ║  Grade C : 3     Grade D : 2 ║
  ║  Grade F : 1                 ║
  ╚══════════════════════════════╝
```

### Error handling (`students_errors.csv`)
```
  [Skipped]           Line 4: Could not parse this row
  [Validation Error]  Line 5: Invalid grade 'Z' for 'Carol Islam'
  [Validation Error]  Line 6: Invalid age 10 for 'David Khan'
  [Validation Error]  Line 7: Invalid marks 110.50 for 'Eva Begum'
```

---

## 🏗 How Flex & Bison Are Used

```
students.csv
     │
     ▼
┌──────────────┐
│  Flex Lexer  │  lexer.l
│              │  Reads characters → emits tokens:
│              │  STRING_VAL, INT_VAL, FLOAT_VAL,
│              │  COMMA, NEWLINE, HEADER
└──────┬───────┘
       │  token stream
       ▼
┌──────────────┐
│ Bison Parser │  parser.y
│              │  Grammar: file → header + records
│              │  Each record → name,age,grade,marks
│              │  Validates fields, calls student_add()
└──────┬───────┘
       │  validated records
       ▼
┌──────────────┐
│  student.c   │
│              │  In-memory array of Student structs
│              │  Reports: table, filter, average, summary
└──────────────┘
```

### Flex (lexer.l) highlights
- Recognizes quoted strings (`"Alice Rahman"`), unquoted strings, floats, ints
- Skips the header row automatically
- Tracks line numbers for accurate error messages
- Skips whitespace around commas

### Bison (parser.y) highlights
- Grammar rule: `record → name COMMA age COMMA grade COMMA marks NEWLINE`
- Validates age (15–99), grade (A/B/C/D/F), marks (0–100)
- Uses `error NEWLINE` rule for graceful error recovery — bad rows are skipped,
  parsing continues with the next row

---

## 📝 BNF Grammar

```
file     → HEADER records | records
records  → record | records record
record   → name COMMA age COMMA grade COMMA marks NEWLINE
         | error NEWLINE
name     → STRING_VAL
age      → INT_VAL | FLOAT_VAL
grade    → STRING_VAL
marks    → FLOAT_VAL | INT_VAL
```

---

## 👩‍💻 Author
Built as a Compiler Design course project demonstrating Flex and Bison
applied to a real-world data parsing problem.
