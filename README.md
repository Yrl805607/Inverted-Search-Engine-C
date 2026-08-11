# Inverted Search Engine in C

## Overview
This project is a Command Line Interface (CLI) based full-text indexing and search engine written in C. It allows fast searching across multiple text files by building an Inverted Index database. 

Instead of reading through every file linearly when searching for a word, the program maps each unique word to the exact files where it occurs along with its frequency count.

## Features
- Full-text indexing of multiple input files.
- Fast word lookups using a Hash Table with chaining.
- Two-tier nested linked lists to manage words and file occurrences dynamically.
- Database backup and restore capabilities (save index to a text file and load it back without re-parsing source files).
- Modular C codebase structured across separate `.c` and `.h` files.
- Automated build process managed with a Makefile.

## Architecture & Data Structures
1. Hash Table: An array of 28 buckets used for $O(1)$ initial bucket resolution.
   - Indices 0–25: Letters A–Z (case-insensitive indexing)
   - Index 26: Numbers (0–9)
   - Index 27: Special characters
2. Main Node (`word` struct): Stores the unique word name, total file count, a pointer to the next word in the hash bucket, and a sub-pointer to the file list.
3. Sub Node (`file` struct): Stores the filename, the occurrence count of the word in that file, and a pointer to the next file node.

## File Structure
- `main.c`: Contains the user menu driver loop.
- `inverted_search.h`: Global structure definitions, macros, and function prototypes.
- `create_database.c`: Reads input files and parses words.
- `store_word.c`: Inserts words into the hash table and handles linked list updates.
- `search.c`: Performs word searches in the database.
- `display_output.c`: Prints search results and formatted database views.
- `write_databasefile.c`: Saves the current hash table to a backup file.
- `create_indexlist.c`: Restores the hash table database from a backup file.
- `hash_utils.c`: Contains the hashing function.
- `Makefile`: Script for compiling and cleaning project files.

## How to Compile and Run

### Prerequisites
Make sure you have GCC and GNU Make installed on your system.

### Build
To compile the project, run:

## Usage

Run the executable and follow the interactive menu prompts:

```text
1. Create DATABASE
2. Display Database
3. Update DATABASE
4. Search
5. Save DATABASE
Enter your choice: 1
```bash
make
