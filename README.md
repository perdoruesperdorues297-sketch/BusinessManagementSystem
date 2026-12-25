
# Business Management System

A command-line application written in C for managing products, inventory, sales, and basic business performance analytics.

## Features

- Register new products
- View all registered products
- Search for products by ID
- Edit product information
- Delete products with confirmation
- Record sales and update inventory automatically
- View sales history
- Calculate inventory value and total sales revenue
- Identify products with low stock
- Save and load data using a local file
- Validate user input

## Technologies

- C
- Standard C Library
- File handling
- Structures and arrays
- Modular programming with header and source files

## Project Structure

```text
BusinessManagementSystem/
├── main.c
├── products.c
├── products.h
├── business_data.dat
└── README.md
```

## How to Compile

Make sure GCC is installed and available in your terminal.

Run:

```bash
gcc main.c products.c -o main.exe
```

## How to Run

On Windows PowerShell:

```powershell
.\main.exe
```

## Data Storage

The application stores product information and sales history in `business_data.dat`. The file is created or updated by the application when data is saved.

Keep this file in the project directory to retain your saved records.

## Purpose

This project demonstrates fundamental C programming concepts through a practical business-management application, including structured data, functions, input validation, inventory operations, sales calculations, and file persistence.
