/*
 * abrahim soleiman
 * analyse text files by reading input file, counting lines, paragraphs, and words -
 *          copying its contents, and catching misspelled words.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define DICTIONARY_FILE "dictionary.txt"

//function prototypes
int countLines(FILE *file);
int countParagraphs(FILE *file);
int countWords(FILE *file);
void copyFile(FILE *source, FILE *destination);
void checkSpelling(FILE *textFile, FILE *dictionaryFile);

int main(int argc, char *argv[]) {
    //check correct number of command line arguments provided
    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    //open input file
    FILE *inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        perror("Error opening input file");
        return 1;
    }

    //open output file
    FILE *outputFile = fopen(argv[2], "w");
    if (outputFile == NULL) {
        perror("Error opening output file");
        fclose(inputFile);
        return 1;
    }

    //open dictionary file 
    FILE *dictionaryFile = fopen(DICTIONARY_FILE, "r");
    if (dictionaryFile == NULL) {
        perror("Error opening dictionary file");
        fclose(inputFile);
        fclose(outputFile);
        return 1;
    }

    //count and return the total number of lines
    int lineCount = countLines(inputFile);
    printf("Total number of lines: %d\n", lineCount);

    //count and return number of paragraphs
    rewind(inputFile); //reset pointer 
    int paragraphCount = countParagraphs(inputFile);
    printf("Total number of paragraphs: %d\n", paragraphCount);

    //copy file contents into output file
    rewind(inputFile); 
    copyFile(inputFile, outputFile);
    printf("File copied successfully.\n");

    //count and return number of words
    rewind(inputFile);
    int wordCount = countWords(inputFile);
    printf("Total number of words: %d\n", wordCount);

    //output a list of misspelled words
    rewind(inputFile); 
    checkSpelling(inputFile, dictionaryFile);

    //close files
    fclose(inputFile);
    fclose(outputFile);
    fclose(dictionaryFile);

    return 0;
}

//function to count lines in file
int countLines(FILE *file) {
    int lines = 0;
    char character;
    while ((character = fgetc(file)) != EOF) {
        if (character == '\n') lines++;
    }
    return lines + 1; 
}

//function to count paragraphs
int countParagraphs(FILE *file) {
    int paragraphs = 0;
    char character;
    int emptyLine = 2; 
    while ((character = fgetc(file)) != EOF) {
        if (character == '\n') {
            emptyLine++;
        } else if (emptyLine >= 2 && !isspace(character)) {
            paragraphs++;
            emptyLine = 0;
        }
    }
    return paragraphs;
}

//function to count words
int countWords(FILE *file) {
    int words = 0;
    char character;
    int inWord = 0;
    while ((character = fgetc(file)) != EOF) {
        if (isspace(character)) {
            if (inWord) {
                words++;
                inWord = 0;
            }
        } else {
            inWord = 1;
        }
    }
    if (inWord) words++; //count the last word if loop ended while you were in a word 
    return words;
}

//function to copy file contents to another file using fprintf
void copyFile(FILE *source, FILE *destination) {
    char buffer[1024];
    //copy portion into buffer then paste into other file, until whole contents have been copied
    while (fgets(buffer, sizeof(buffer), source) != NULL) {
        fprintf(destination, "%s", buffer);
    }
}


//function to remove non-letters from words
void stripPunctuation(char *word) {
    int i, j = 0;
    char temp[MAX_WORD_LENGTH];

    for (i = 0; word[i]; i++) {
        if (isalpha(word[i])) {  //keep only letters
            temp[j++] = word[i];
        }
    }
    temp[j] = '\0';
    strcpy(word, temp);  //copy cleaned word back
}

//function to check for misspelled words
void checkSpelling(FILE *textFile, FILE *dictionaryFile) {
    char word[MAX_WORD_LENGTH];
    char dictWord[MAX_WORD_LENGTH];
    int found;

    printf("Misspelled words:\n");
    while (fscanf(textFile, "%s", word) != EOF) {
        stripPunctuation(word);  //remove punctuation off word by calling stripPunctuation
        for (int i = 0; word[i]; i++) {
            word[i] = tolower(word[i]);
        }

        found = 0;
        rewind(dictionaryFile);
        while (fscanf(dictionaryFile, "%s", dictWord) != EOF) {
            for (int i = 0; dictWord[i]; i++) {
                dictWord[i] = tolower(dictWord[i]);
            }

            if (strcmp(word, dictWord) == 0) {
                found = 1;
                break;
            }
        }

        if (!found && word[0] != '\0') {  
            printf("%s\n", word);
        }
    }
}