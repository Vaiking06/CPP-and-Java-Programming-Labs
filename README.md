# C++ and Java Programming Labs

A collection of C++ and Java programming laboratory assignments, exercises, and practice projects covering fundamental programming concepts, object-oriented design, data structures, and software development.

This repository contains coursework and implementations in both C++ and Java, organized by programming language and laboratory assignment.

---

## Repository Overview

| Language | Labs | Focus |
|---|---|---|
| C++ | Lab 1–5 | Procedural programming, OOP, inheritance, polymorphism, file handling and persistence |
| Java | Lab 1–4 | Encapsulation, constructors, inheritance, interfaces, abstraction and multithreading |
| Additional | Practice Projects | Independent Java and C++ programming exercises |

---

# C++ Programming Labs

## Lab 1 – Procedural Programming in C

**Directory:** `CPP/Lab1/`

Implementation of a calendar scheduling system for the Summer Olympics using C.

### Concepts Covered

- Structures and user-defined data types.
- Dynamic memory allocation.
- Arrays and pointers.
- String manipulation.
- File and input handling.
- Command-line argument processing.
- Error handling and validation.
- Calendar and event scheduling.

The system manages multiple venues, each with its own event calendar, supporting venue creation, deletion, event scheduling, and conflict detection.

## Lab 2 – Object-Oriented Programming in C++

**Directory:** `CPP/Lab2/`

Reimplementation of the Olympic calendar scheduling system using object-oriented design principles.

### Concepts Covered

- Object-oriented design methodology.
- Classes and objects.
- Data members and member functions.
- Encapsulation.
- Constructors.
- Relationships between entities.
- UML class diagrams.

The procedural implementation from Lab 1 is redesigned using C++ classes while preserving the original program's functionality.

## Lab 3 – Advanced Event and Congregation Management

**Directory:** `CPP/Lab3/`

Extension of the calendar scheduling system to support multiple large-scale congregations, including games, concerts, conferences, and conventions.

### Features

- Managing multiple congregations simultaneously.
- Adding and deleting venues and events independently for each congregation.
- Supporting international venue addresses.
- Date handling using `YYYY-MM-DD`.
- Time handling using `hh:mm`.
- Event scheduling with 15-minute time alignment.
- Minimum event duration constraints.
- Venue cleaning intervals between consecutive events.
- Cross-day scheduling validation.

### Concepts Covered

- Object-oriented modelling.
- Class relationships.
- Encapsulation and abstraction.
- Dynamic memory management.
- Date and time processing.
- Input validation and scheduling constraints.

## Lab 4 – Inheritance and Specialized Event Management

**Directory:** `CPP/Lab4/`

Further extension of the congregation management application through specialized classes and inheritance.

The system introduces different congregation types and their associated programs, events, and venue requirements.

### Concepts Covered

- Inheritance.
- Base and derived classes.
- Class hierarchies.
- Polymorphism.
- Specialized event and venue management.
- Type-specific validation.
- Object-oriented extensibility.

The implementation introduces specialized requirements for different congregation categories, including games, conferences, and concerts.

## Lab 5 – Zoo Animal Management System

**Directory:** `CPP/Lab5/`

Implementation of a zoo animal management system with support for multiple animal categories and persistent data storage.

### Features

- Managing multiple categories of animal species.
- Adding, deleting, and displaying animal records.
- Saving the database to a file.
- Loading previously stored records on startup.
- Maintaining database state across program executions.
- Exception handling for file-related errors.

### Concepts Covered

- Inheritance and polymorphism.
- Virtual functions.
- Virtual destructors.
- Dynamic memory management.
- STL vectors or lists.
- File handling and persistence.
- Exception handling using `try`, `throw`, and `catch`.
- Makefiles and compilation.

---

# Java Programming Labs

## Lab 1 – Encapsulation and Constructors

**Directory:** `JAVA/Lab1/`

Development of a basic e-commerce customer management module called **ShopEase**.

### Features

- Customer information management.
- Shopping cart implementation.
- Product management.
- Automatically generated product IDs.
- Constructor overloading.
- Controlled access to customer and product information.

### Concepts Covered

- Classes and objects.
- Encapsulation.
- Private data members.
- Constructors and constructor overloading.
- Accessor methods.
- Object composition.

## Lab 2 – Inheritance and Polymorphism

**Directory:** `JAVA/Lab2/`

Extension of the ShopEase application to support different customer types and product categories.

### Features

- Regular and premium customers.
- Premium customer discounts.
- Electronics and fashion product categories.
- Product stock management.
- Prevention of adding out-of-stock products to shopping carts.

### Concepts Covered

- Inheritance.
- Base and derived classes.
- Method overriding.
- Polymorphism.
- Specialized object behaviour.
- Code reusability.

## Lab 3 – Abstraction, Interfaces and Order Management

**Directory:** `JAVA/Lab3/`

Extension of ShopEase with an order management system and multiple payment methods.

### Features

- Order creation and processing.
- Online and in-store orders.
- Credit card payment processing.
- PayPal payment processing.
- Order total calculation.
- Premium customer discount integration.

### Concepts Covered

- Abstract classes.
- Interfaces.
- Method overriding.
- Runtime polymorphism.
- Abstraction.
- Extensible payment processing.

## Lab 4 – EduQuiz Online Quiz Management System

**Directory:** `JAVA/Lab4/`

Development of an online quiz management application called **EduQuiz**.

The application supports student and administrator roles, user authentication, quiz creation, question management, quiz participation, and scoring.

### Features

- Student and administrator registration.
- User authentication and login.
- Role-based access control.
- Quiz creation and management.
- Question addition and management.
- Student quiz participation.
- Answer evaluation and scoring.
- Concurrent student participation.

### Concepts Covered

- Object-oriented design.
- Inheritance and abstraction.
- Encapsulation.
- Multithreading.
- Thread synchronization.
- Concurrent execution.
- User and role management.

---

# Additional Practice and Projects

Apart from the prescribed laboratory assignments, the repository also contains independent practice programs and additional projects.

## MyLearning

**Directory:** `JAVA/MyLearning/`

A collection of Java practice programs exploring:

- Java fundamentals.
- Type casting.
- Strings and string manipulation.
- Vectors.
- Maps and collections.
- Basic multithreading.
- Main thread execution.

## Number Guessing Game

**Directory:** `JAVA/numbergame/`

An implementation of a number-guessing game with Java and C++ components.

Includes:
- Java implementation.
- C++ implementation.
- Header file for the C++ implementation.
- Shared library component.

## Practice Programs

**Directory:** `JAVA/practice/`

Additional Java and C++ practice programs, helper classes, and test files.

---

## Technologies and Concepts

| Category | Topics |
|---|---|
| Programming Languages | C, C++, Java |
| Programming Paradigms | Procedural Programming, Object-Oriented Programming |
| OOP Principles | Encapsulation, Inheritance, Polymorphism, Abstraction |
| Memory Management | Dynamic Memory Allocation |
| Data Structures | Arrays, Vectors, Lists, Maps |
| File Handling | File I/O, Persistent Storage |
| Exception Handling | Try, Throw, Catch |
| Java Features | Constructors, Interfaces, Abstract Classes |
| Concurrency | Multithreading, Thread Synchronization |
| C++ Features | Virtual Functions, Virtual Destructors, STL |
| Build Tools | Makefiles, C++ Compilation |

---

## Repository Structure

```text
CPP-and-Java-Programming-Labs/
│
├── CPP/
│   ├── Lab1/
│   ├── Lab2/
│   ├── Lab3/
│   ├── Lab4/
│   └── Lab5/
│
├── JAVA/
│   ├── Lab1/
│   ├── Lab2/
│   ├── Lab3/
│   ├── Lab4/
│   │
│   ├── MyLearning/
│   ├── numbergame/
│   └── practice/
│
├── .gitignore
├── LICENSE
└── README.md
```

---

## License

This repository is licensed under the MIT License. See the [LICENSE](LICENSE) file for details.
