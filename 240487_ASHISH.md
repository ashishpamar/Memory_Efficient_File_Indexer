# Memory-Efficient Versioned File Indexer

**Course:** CS253 – Software Development and Operations
**Student Name:** Jarapla Ashish Pamar
**Roll Number:** 240487



## Overview

This program implements a **memory-efficient versioned file indexer** in C++.
It processes large text files incrementally using a **fixed-size buffer** and builds a **word-level frequency index**.

The system supports multiple versions of indexed files and can execute analytical queries efficiently without loading the entire dataset into memory.



## Features

* Incremental file processing using a fixed buffer (256 - 1024 KB)
* Case-insensitive word indexing
* Support for multiple dataset versions
* Efficient query processing

Supported queries:

* Word frequency query
* Top-K frequent words query
* Difference query between two versions



## Object-Oriented Design

### Classes Implemented

**BufferedFileReader**

* Reads large files incrementally using a fixed buffer.

**Tokenizer**

* Extracts words from text.
* Words are defined as contiguous alphanumeric characters.

**VersionedIndexer**

* Maintains a word frequency index for each version.

**Query (Abstract Base Class)**

* Defines a virtual interface for query execution.

Derived classes:

* `WordQuery`
* `DiffQuery`
* `TopKQuery`



## C++ Concepts Demonstrated

* Inheritance
* Runtime polymorphism (virtual functions)
* Function overloading
* Templates
* Exception handling
* STL containers



## Compilation

Compile using:

g++ 240487_ASHISH.cpp -o analyzer


## Example Commands

### Word Query

.\analyzer.exe --file test_logs.txt --version v1 --buffer 256 --query word --word error

### Top-K Query

.\analyzer.exe --file test_logs.txt --version v1 --buffer 256 --query top --top 10

### Difference Query

.\analyzer.exe --file1 test_logs.txt --version1 v1 --file2 verbose_logs.txt --version2 v2 --buffer 256 --query diff --word error



## Output Format

### Word Query Output

Version: v1
Count: <frequency>
Buffer Size (KB): <buffer_size>
Execution Time (s): <time>

### Top-K Query Output

Version: v1
Top K Words:
error : 1209558
warning : 456789
info : 345678
Buffer Size (KB): <buffer_size>
Execution Time (s): <time>

### Difference Query Output

Version1: v1
Version2: v2
Difference: <frequency_difference>

Buffer Size (KB): <buffer_size>
Execution Time (s): <time>


## Memory Efficiency

The program ensures memory usage remains independent of file size.
The program processes files using a fixed-size buffer (256–1024 KB). 
The entire file is never loaded into memory.
Memory consumption grows only with the number of unique words stored in the index.


