# Address Book Application
Address Book Application in C for managing contacts with add, search, edit, delete, and sort functionalities using file handling.


The **Address Book Application** is a console-based application developed in **C** for efficiently managing contact information. It provides a menu-driven interface that allows users to add, search, edit, delete, display, and sort contacts. Contact details are stored in a file, ensuring data persistence across program executions.

This project demonstrates the practical application of core C programming concepts, including structures, file handling, modular programming, string manipulation, and input validation.

## Features

* Add new contacts
* Search contacts
* Edit existing contacts
* Delete contacts
* Display all contacts
* Sort contacts alphabetically
* Validate user input
* Store contact information using file handling

## Technologies Used

* C Programming
* Structures
* File Handling
* String Handling
* Modular Programming
* Input Validation

## Project Structure

```text id="buxe7k"
├── main.c        # Main menu and program execution
├── contact.c     # Contact management operations
├── contact.h     # Structure definitions and function declarations
├── sort.c        # Contact sorting functionality
├── validate.c    # Input validation functions
└── data.txt      # Contact storage file
```

## How It Works

1. Displays a menu-driven interface for user interaction.
2. Allows users to add, search, edit, delete, display, and sort contacts.
3. Validates user input before storing contact details.
4. Saves contact information to a file for persistent storage.
5. Loads existing contacts when the application starts.

## Compilation

```bash id="kmc41d"
gcc main.c contact.c sort.c validate.c -o addressbook
```

## Execution

```bash id="e9tqtm"
./addressbook
```

## Learning Outcomes

* Modular software development in C
* File handling operations
* Structure-based data management
* String processing techniques
* Input validation methods
* Menu-driven application design

## Future Enhancements

* Password-protected access
* Advanced search functionality
* Contact import/export support
* Backup and restore options
* Graphical User Interface (GUI)
