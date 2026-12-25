#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define ALPHABET_SIZE 26
#define MAX_WORD_LENGTH 100

typedef struct TrieNode {
    struct TrieNode *children[ALPHABET_SIZE];
    int isEndOfWord;
} TrieNode;


TrieNode *createNode() {
    TrieNode *node = malloc(sizeof(TrieNode));

    if (node == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        node->children[i] = NULL;
    }

    node->isEndOfWord = 0;
    return node;
}


int validWord(const char *word) {
    int length = strlen(word);

    if (length == 0 || length >= MAX_WORD_LENGTH) {
        return 0;
    }

    for (int i = 0; word[i] != '\0'; i++) {
        if (word[i] < 'a' || word[i] > 'z') {
            return 0;
        }
    }

    return 1;
}


void insertWord(TrieNode *root, const char *word) {
    if (!validWord(word)) {
        printf("Use lowercase letters only (a-z).\n");
        return;
    }

    TrieNode *current = root;

    for (int i = 0; word[i] != '\0'; i++) {
        int index = word[i] - 'a';

        if (current->children[index] == NULL) {
            current->children[index] = createNode();
        }

        current = current->children[index];
    }

    current->isEndOfWord = 1;
    printf("Word added successfully!\n");
}


TrieNode *findPrefix(TrieNode *root, const char *prefix) {
    TrieNode *current = root;

    for (int i = 0; prefix[i] != '\0'; i++) {
        int index = prefix[i] - 'a';

        if (index < 0 || index >= ALPHABET_SIZE) {
            return NULL;
        }

        if (current->children[index] == NULL) {
            return NULL;
        }

        current = current->children[index];
    }

    return current;
}


int searchWord(TrieNode *root, const char *word) {
    TrieNode *node = findPrefix(root, word);

    return node != NULL && node->isEndOfWord;
}


void showSuggestions(
    TrieNode *node,
    char *word,
    int level,
    int *found
) {
    if (node == NULL || level >= MAX_WORD_LENGTH - 1) {
        return;
    }

    if (node->isEndOfWord) {
        word[level] = '\0';
        printf(" - %s\n", word);
        (*found)++;
    }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        if (node->children[i] != NULL) {
            word[level] = 'a' + i;

            showSuggestions(
                node->children[i],
                word,
                level + 1,
                found
            );
        }
    }
}


void autocomplete(TrieNode *root, const char *prefix) {
    if (!validWord(prefix)) {
        printf("Enter a valid lowercase prefix.\n");
        return;
    }

    TrieNode *node = findPrefix(root, prefix);

    if (node == NULL) {
        printf("No suggestions found.\n");
        return;
    }

    char word[MAX_WORD_LENGTH];
    strcpy(word, prefix);

    int found = 0;

    printf("\nSuggestions:\n");

    showSuggestions(
        node,
        word,
        strlen(prefix),
        &found
    );

    if (found == 0) {
        printf("No suggestions found.\n");
    }
}


void freeTrie(TrieNode *node) {
    if (node == NULL) {
        return;
    }

    for (int i = 0; i < ALPHABET_SIZE; i++) {
        freeTrie(node->children[i]);
    }

    free(node);
}


int main() {
    TrieNode *root = createNode();

    insertWord(root, "apple");
    insertWord(root, "application");
    insertWord(root, "apply");
    insertWord(root, "app");
    insertWord(root, "banana");
    insertWord(root, "ball");
    insertWord(root, "bat");

    int choice;
    char word[MAX_WORD_LENGTH];

    while (1) {
        printf("\n===== AUTOCOMPLETE SYSTEM =====\n");
        printf("1. Add Word\n");
        printf("2. Search Word\n");
        printf("3. Get Suggestions\n");
        printf("4. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input!\n");
            break;
        }

        getchar();

        if (choice == 1) {
            printf("Enter word: ");
            fgets(word, sizeof(word), stdin);
            word[strcspn(word, "\n")] = '\0';

            insertWord(root, word);
        }
        else if (choice == 2) {
            printf("Enter word: ");
            fgets(word, sizeof(word), stdin);
            word[strcspn(word, "\n")] = '\0';

            if (validWord(word) && searchWord(root, word)) {
                printf("Word found!\n");
            } else {
                printf("Word not found!\n");
            }
        }
        else if (choice == 3) {
            printf("Enter prefix: ");
            fgets(word, sizeof(word), stdin);
            word[strcspn(word, "\n")] = '\0';

            autocomplete(root, word);
        }
        else if (choice == 4) {
            printf("Exiting...\n");
            break;
        }
        else {
            printf("Invalid choice!\n");
        }
    }

    freeTrie(root);
    return 0;
}
