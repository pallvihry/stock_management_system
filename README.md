# Small Shop Stock Management System

## Project Overview

This project is a console-based Stock Management System developed using the C programming language. It helps small shops manage products, monitor stock quantities and calculate inventory values.

## Features

- Add new stock items
- View all stock items
- Update stock quantity and unit price
- Identify low-stock products
- Calculate total stock value
- Delete stock items
- Search by item number or name
- Validate user input
- Exit the application safely

## Technologies Used

- C programming language
- Visual Studio Code
- Microsoft C/C++ extension
- Apple Clang compiler (macOS)
- GCC compiler (Windows)
- Git and GitHub for version control

## How to Compile and Run

### macOS

Open the project folder in VS Code and enter the following commands in the integrated terminal:

`clang -std=c11 -Wall -Wextra main.c -o stock`

`./stock`

### Windows

Using an installed and configured GCC compiler:

`gcc -std=c11 -Wall -Wextra main.c -o stock.exe`

`.\stock.exe`

## System Requirements

- A C compiler
- Visual Studio Code or another suitable code editor
- Windows, macOS or Linux

## Program Design

The application uses parallel arrays, functions, loops, conditional statements and input validation. It supports a maximum of 100 stock items. Products with quantities below five are identified as low stock.

## Testing

The application has been compiled and launched on Windows and macOS. Testing screenshots demonstrate stock management operations, calculations and invalid menu input handling.

Testing evidence is stored in the Testing_Evidence folder.

## Limitations

- Maximum capacity of 100 stock items.
- Stock information is lost when the program exits.
- The application does not include a database or graphical interface.

## Future Improvements

- Permanent file storage.
- Improved numeric input validation.
- Dynamic stock capacity.
- Improved reporting functionality.

## Author

Pallvi
