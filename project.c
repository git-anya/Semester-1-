#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 5000
#define WORD_LEN 50
#define TEXT_SIZE 100000

// Function to convert text into lowercase
void toLowerCase(char text[])
{
    int i;

    for (i = 0; text[i] != '\0'; i++)
    {
        text[i] = tolower((unsigned char)text[i]);
    }
}

// Function to read contents from a file
int readFile(char filename[], char text[], int size)
{
    FILE *fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("Error opening file: %s\n", filename);
        return 0;
    }

    size_t len = fread(text, 1, size - 1, fp);
    text[len] = '\0';

    if (ferror(fp))
    {
        printf("Error reading file: %s\n", filename);
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}

// Function to generate bigrams
int generateBigrams(char text[], char bigrams[][WORD_LEN * 2])
{
    char words[MAX_WORDS][WORD_LEN];
    int count = 0, j = 0;
    int i;

    for (i = 0; ; i++)
    {
        if (isalnum((unsigned char)text[i]))
        {
            if (j < WORD_LEN - 1)
            {
                words[count][j++] = text[i];
            }
        }
        else
        {
            if (j > 0)
            {
                words[count][j] = '\0';
                count++;
                j = 0;

                if (count >= MAX_WORDS)
                    break;
            }

            if (text[i] == '\0')
                break;
        }
    }

    int n = 0;

    for (i = 0; i < count - 1; i++)
    {
        snprintf(bigrams[n], WORD_LEN * 2, "%s %s",
                 words[i], words[i + 1]);
        n++;
    }

    return n;
}

// Main function
int main(int argc, char *argv[])
{
    char text1[TEXT_SIZE], text2[TEXT_SIZE];

    char bigrams1[MAX_WORDS][WORD_LEN * 2];
    char bigrams2[MAX_WORDS][WORD_LEN * 2];

    int n1, n2, match = 0;
    int used[MAX_WORDS] = {0};

    float similarity;

    // Check command-line arguments
    if (argc != 3)
    {
        printf("Usage: %s <document1> <document2>\n", argv[0]);
        return 1;
    }

    printf("PLAGIARISM DETECTION USING N-GRAMS\n");

    // Read both documents
    if (!readFile(argv[1], text1, sizeof(text1)))
        return 1;

    if (!readFile(argv[2], text2, sizeof(text2)))
        return 1;

    printf("\nBoth documents loaded successfully!\n");

    // Convert text into lowercase
    toLowerCase(text1);
    toLowerCase(text2);

    // Generate bigrams
    n1 = generateBigrams(text1, bigrams1);
    n2 = generateBigrams(text2, bigrams2);

    printf("\nGenerating bigrams...");
    printf("\nComparing documents...");

    // Compare bigrams
    for (int i = 0; i < n1; i++)
    {
        for (int j = 0; j < n2; j++)
        {
            if (strcmp(bigrams1[i], bigrams2[j]) == 0
                && used[j] == 0)
            {
                match++;
                used[j] = 1;
                break;
            }
        }
    }

    // Calculate similarity percentage
    if (n1 + n2 - match == 0)
        similarity = 0;
    else
        similarity = (float)match /
                     (n1 + n2 - match) * 100;

    // Display results
    printf("\n\n========== RESULTS ==========\n");

    printf("Bigrams in Document 1: %d\n", n1);
    printf("Bigrams in Document 2: %d\n", n2);
    printf("Matching Bigrams: %d\n", match);

    printf("Similarity Percentage: %.2f%%\n", similarity);

    if (similarity >= 50)
        printf("\nHigh textual similarity detected.\n");
    else
        printf("\nLow textual similarity detected.\n");

    printf("=============================\n");

    return 0;
}
