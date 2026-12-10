# Address Book-Menu Driven System in C

## Overview

A menu-driven Address Book Management System developed using C programming. The application allows users to
add, search, edit, delete, and display contacts. It stores contact details in a CSV file so that saved
information can be loaded whenever the program is executed again.

## Features

 - **Add Contact**: Add a new contact with name, phone number, and email address.
 - **Search Contact**: Search for contacts using name, phone number, or email address.
 - **Edit Contact**: Update the name, phone number, or email address of an existing contact.
 - **Delete Contact**: Remove a selected contact after confirmation.
 - **List Contacts**: Display all available contacts in a structured format.
 - **Input Validation**: Validate phone numbers and email addresses before saving.
 - **Duplicate Checking:** Prevent duplicate phone numbers and email addresses.
 - **Data Persistence**: Save contact details in a CSV file and load them when the application starts.

## Technologies Used

 - Programming Language: C
 - File Handling: Standard C file I/O
 - Data Storage: CSV file
 - Libraries: stdio.h, string.h, ctype.h

## Concepts Implemented

 - Structures
 - Arrays and strings
 - Pointers
 - Functions and modular programming
 - String manipulation
 - File handling (`fopen`, `fscanf`, `fprintf`, `fclose`)
 - Input validation using conditional statements and loops
 - Searching, updating, and deleting records

## Project Structure

 ```text
 Address-Book/
 │
 ├── main.c             # Menu navigation and program execution
 ├── addressbook.c      # Contact operations and file handling
 ├── addressbook.h      # Structure definitions and function declarations
 └── README.md
 
```

The `database.csv` file is created locally to store contact information and is not included in the source files.

##Compilation

Compile the source files using GCC:

 ```bash
 gcc main.c addressbook.c -o addressbook
 ```

##Execution

 Run the application:

 ```bash
 ./addressbook
 ```

## Data Storage

 Contact details are stored in `database.csv` in the following format:

 ```text
 Name,Phone,Email
 ```

The application loads previously saved contacts when it starts and saves the updated contact details to the CSV file when the user exits.

## Input Validation

 - Phone numbers must contain exactly 10 digits and start with a digit from 6 to 9.
 - Email addresses must start with an alphabet, contain `@`, and end with `.com`.
 - Duplicate phone numbers and email addresses are not accepted.

## Author

**Aishwarya Suresh**

Electronics and Communication Engineering


