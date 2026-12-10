
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_LENGTH 200

char lines[MAX_LINES][MAX_LENGTH];
int count = 0;

// Read a line of input
void readText(char str[], int size) {
    fgets(str, size, stdin);
    str[strcspn(str, "\n")] = '\0';
}

// Insert a line
void insertLine() {
    int pos;
    char text[MAX_LENGTH];

    if (count == MAX_LINES) {
        printf("Document is full!\n");
        return;
    }

    printf("Enter line number: ");
    if (scanf("%d", &pos) != 1) {
        printf("Invalid input!\n");
        while (getchar() != '\n');
        return;
    }
    getchar();

    if (pos < 1 || pos > count + 1) {
        printf("Invalid line number!\n");
        return;
    }

    printf("Enter text: ");
    readText(text, MAX_LENGTH);

    for (int i = count; i >= pos; i--) {
        strcpy(lines[i], lines[i - 1]);
    }

    strcpy(lines[pos - 1], text);
    count++;

    printf("Line inserted successfully!\n");
}

// Delete a line
void deleteLine() {
    int pos;

    printf("Enter line number to delete: ");
    if (scanf("%d", &pos) != 1) {
        printf("Invalid input!\n");
        while (getchar() != '\n');
        return;
    }
    getchar();

    if (pos < 1 || pos > count) {
        printf("Invalid line number!\n");
        return;
    }

    for (int i = pos - 1; i < count - 1; i++) {
        strcpy(lines[i], lines[i + 1]);
    }

    count--;

    printf("Line deleted successfully!\n");
}

// Display document
void displayDocument() {
    if (count == 0) {
        printf("Document is empty!\n");
        return;
    }

    printf("\n----- DOCUMENT -----\n");

    for (int i = 0; i < count; i++) {
        printf("%d. %s\n", i + 1, lines[i]);
    }
}

// Save document
void saveFile() {
    FILE *fp = fopen("document.txt", "w");

    if (fp == NULL) {
        printf("Unable to save file!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s\n", lines[i]);
    }

    fclose(fp);
    printf("File saved successfully!\n");
}

// Load document
void loadFile() {
    FILE *fp = fopen("document.txt", "r");
    char buffer[MAX_LENGTH];
    int newCount = 0;

    if (fp == NULL) {
        printf("File not found!\n");
        return;
    }

    while (newCount < MAX_LINES &&
           fgets(buffer, MAX_LENGTH, fp) != NULL) {

        if (strchr(buffer, '\n') == NULL &&
            !feof(fp)) {
            printf("A line is too long. Loading stopped.\n");
            break;
        }

        buffer[strcspn(buffer, "\n")] = '\0';
        buffer[strcspn(buffer, "\r")] = '\0';

        strcpy(lines[newCount], buffer);
        newCount++;
    }

    count = newCount;

    fclose(fp);
    printf("File loaded successfully!\n");
}

// Search for a word
void searchWord() {
    char word[MAX_LENGTH];
    int found = 0;

    printf("Enter word to search: ");
    readText(word, MAX_LENGTH);

    if (word[0] == '\0') {
        printf("Search text cannot be empty!\n");
        return;
    }

    for (int i = 0; i < count; i++) {
        if (strstr(lines[i], word) != NULL) {
            printf("Found in line %d: %s\n",
                   i + 1, lines[i]);
            found = 1;
        }
    }

    if (!found) {
        printf("Word not found!\n");
    }
}

// Replace all occurrences in a line
int replaceText(char line[], char old[], char newText[]) {
    char result[MAX_LENGTH];
    char *p = line;
    char *match;
    int used = 0;
    int oldLen = strlen(old);
    int newLen = strlen(newText);

    while ((match = strstr(p, old)) != NULL) {
        int partLen = match - p;

        if (used + partLen + newLen >= MAX_LENGTH)
            return 0;

        memcpy(result + used, p, partLen);
        used += partLen;

        memcpy(result + used, newText, newLen);
        used += newLen;

        p = match + oldLen;
    }

    int remaining = strlen(p);

    if (used + remaining >= MAX_LENGTH)
        return 0;

    memcpy(result + used, p, remaining);
    used += remaining;
    result[used] = '\0';

    strcpy(line, result);
    return 1;
}

// Find and replace
void findReplace() {
    char old[MAX_LENGTH], newText[MAX_LENGTH];
    int found = 0;

    printf("Enter word to find: ");
    readText(old, MAX_LENGTH);

    if (old[0] == '\0') {
        printf("Search text cannot be empty!\n");
        return;
    }

    printf("Enter replacement: ");
    readText(newText, MAX_LENGTH);

    for (int i = 0; i < count; i++) {
        if (strstr(lines[i], old) != NULL) {
            if (replaceText(lines[i], old, newText)) {
                found = 1;
            } else {
                printf("Replacement too long in line %d!\n", i + 1);
            }
        }
    }

    if (found)
        printf("Text replaced successfully!\n");
    else
        printf("No replacement made.\n");
}

// Count lines and words
void countWords() {
    int words = 0;

    for (int i = 0; i < count; i++) {
        int inWord = 0;

        for (int j = 0; lines[i][j] != '\0'; j++) {
            if (isspace((unsigned char)lines[i][j])) {
                inWord = 0;
            } else if (!inWord) {
                words++;
                inWord = 1;
            }
        }
    }

    printf("Total lines: %d\n", count);
    printf("Total words: %d\n", words);
}

// Main function
int main() {
    int choice;

    loadFile();

    while (1) {
        printf("\n===== SIMPLE LINE EDITOR =====\n");
        printf("1. Insert Line\n");
        printf("2. Delete Line\n");
        printf("3. Display Document\n");
        printf("4. Save File\n");
        printf("5. Load File\n");
        printf("6. Search Word\n");
        printf("7. Find and Replace\n");
        printf("8. Count Lines and Words\n");
        printf("9. Exit\n");

        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid choice!\n");
            while (getchar() != '\n');
            continue;
        }
        getchar();

        switch (choice) {
            case 1:
                insertLine();
                break;

            case 2:
                deleteLine();
                break;

            case 3:
                displayDocument();
                break;

            case 4:
                saveFile();
                break;

            case 5:
                loadFile();
                break;

            case 6:
                searchWord();
                break;

            case 7:
                findReplace();
                break;

            case 8:
                countWords();
                break;

            case 9:
                printf("Thank you for using Line Editor!\n");
                return 0;

            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}
