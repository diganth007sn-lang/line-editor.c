
# Simple Line Editor - Help Guide

## Available Commands

1. Insert Line
   Enter a line number and text to insert.

   Example: Insert at line 1 -> Hello World

2. Delete Line
   Enter the line number to delete.

   Example: Delete line 2

3. Display Document
   Displays all lines with their line numbers.

4. Save File
   Saves the document into document.txt.

5. Load File
   Loads previously saved text from document.txt.

6. Search Word
   Searches for a word and displays matching lines.

7. Find and Replace
   Replaces all occurrences of a word in the document.

8. Count Lines and Words
   Displays total number of lines and words.

9. Exit
   Closes the editor.

## Compilation

gcc line_editor.c -o line_editor

## Run

./line_editor

## Storage

The editor uses document.txt to store the document.
Maximum capacity: 100 lines.
Maximum line length: 199 characters.
