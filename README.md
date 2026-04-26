# Custom Analytical Database Engine (C++)

## 📌 Overview
This project is a lightweight analytical database engine implemented in C++, built **from scratch without using external database systems**.

It supports SQL-like queries, indexing, and aggregation, and demonstrates core database internals including query parsing, execution, and storage design.

---

## 🧠 Key Features

### 📊 SQL-like Query Support
- SELECT *
- WHERE filtering
- Logical operators: AND, OR
- Aggregations:
  - SUM
  - MIN
  - MAX
  - COUNT
  - AVG

---

### ⚡ LSM Tree Indexing
- Custom implementation of Log-Structured Merge Tree (LSM Tree)
- Enables efficient data access
- Features:
  - fast inserts via memtable
  - indexed lookups
  - structured data organization

---

### 🧱 Data Model
- TableSchema – defines table structure
- Row – stores record data (indexed + fact values)
- FactTable – manages storage and indexing
- DatabaseManager – coordinates query execution

---

### 🔎 Query Processing Pipeline

Query (string)
   ↓
SQLParser
   ↓
Query Object
   ↓
DatabaseManager
   ↓
FactTable + LSM Indexes
   ↓
Result

---

### 📁 Persistence
- Data loaded from:
  - schema files (schema1.txt)
  - data files (sales_data.txt)
  - configuration (tables.cfg)
- Simulates a basic storage layer

---

### 🧪 Testing
Includes test benches for:
- LSM Tree
- SQL Parser
- FactTable
- Aggregation logic

---

## 🏗️ Architecture

- Parser Layer
  - Converts query strings into structured representations

- Execution Layer
  - Applies filtering and aggregation logic

- Storage Layer
  - Handles data storage and indexing using LSM Trees

---

## 🚀 Example Query

SELECT SUM(sales)
WHERE region = "EU" AND product = "A"

---

## 🛠️ Technologies
- C++
- STL (maps, vectors, etc.)
- File-based storage

---

## ⚠️ Limitations
This is an educational project and does not include:
- concurrency control (no transactions / ACID)
- advanced query optimization
- disk-level LSM compaction strategies
- distributed processing

---

## 🎯 Learning Goals
- Database internals
- Indexing structures (LSM Trees)
- Query parsing and execution
- Systems design in C++

---

## 👤 Author
Nemanja Nikolic
School of Electrical Engineering (ETF), University of Belgrade
