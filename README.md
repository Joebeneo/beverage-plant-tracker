# Beverage Plant Operations Tracker

A console program written in C++ for tracking the production lines of a beverage plant.
I made it as a single source file so it is easy to compile and submit. Everything runs
in the terminal, and there is no file saving, so the data only stays around while the
program is open.

## What the program does

When you start it, a text menu shows up. From there you can add a new production line,
look at the lines you have saved, print a detailed report for every line, or combine the
batch totals of two lines. You keep choosing menu options until you decide to exit.

The program can hold up to ten lines at once. It uses an array of base class pointers to
store them, which means all three line types can sit together in the same array.

## Line types

There are three kinds of lines you can add:

1. Carbonated line. Tracks bottles per minute and CO2 pressure.
2. Non carbonated line. Tracks volume in liters and temperature.
3. Flavored carbonated line. Works like a carbonated line but also keeps a flavor name.

## C++ topics shown in the code

This project was meant to put several first year topics into one working program. The
list below shows what you can find inside, and the comments in the source point each one out.

* Variables, data types, constants, and literals
* Arithmetic, relational, and logical operators
* if and else along with switch
* while, do-while, and for loops
* An array that stores the production line records
* Classes with constructors and destructors
* Two namespaces, one named Plant and one named Report
* References for updating data in place
* Method and function overloading
* Single, multilevel, and hierarchical inheritance
* Encapsulation through private data with getters and setters
* Runtime polymorphism using a base class pointer array
* Virtual functions and a pure virtual function
* A virtual destructor in the base class
* Operator overloading on the plus sign to combine batch totals

## How to compile

You need a C++ compiler such as g++. Open a terminal in the folder that has the file and run:

```
g++ -o tracker main.cpp
```

## How to run

After it compiles, start the program with:

```
./tracker
```

On Windows the command is usually:

```
tracker.exe
```

## How to use the menu

1. Add Production Entry. Pick a line type, then type in the name and the values it asks for.
2. View All Lines. Shows a short list of every line you have added so far.
3. Generate Summary Report. Prints a full report for each line. Each line type prints its
   own format because of polymorphism.
4. Combine Two Lines. Pick two lines by number and the program adds their batch totals using
   the overloaded plus operator. It also gives a small bonus to the first line.
5. Exit. Closes the program and cleans up the memory it used.

## A small note

The destructor messages that print when you exit are there on purpose. They show that each
object is being deleted in the right order and that the memory is freed.

## Author

Joebeneo
