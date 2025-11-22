# Minibash

Minibash is a custom command-line interface (CLI) tool written in C. It provides a shell-like environment with user authentication and database capabilities.

## Features

- **User Authentication**: Support for username and password via command-line arguments.
- **Interactive Shell**: Utilizes GNU Readline for command input and history.
- **Database Integration**: Includes headers for database file handling.

## Prerequisites

- GCC Compiler
- GNU Make
- `libreadline` development library

## Building the Project

To build the project, navigate to the `minibash` directory and run:

```bash
make
```

This will compile the source code and generate the executable in the `bin` directory.

## Usage

Run the executable from the `bin` directory:

```bash
./bin/bash [options]
```

### Options

- `-u <username>`: Specify the username.
- `-p <password>`: Specify the password.
- `-h`: Display the help message.

## Project Structure

- `src/`: Source files (`main.c`, `file.c`, `user.c`)
- `include/`: Header files (`db.h`)
- `bin/`: Compiled executable location
- `obj/`: Object files location
- `Makefile`: Build configuration
