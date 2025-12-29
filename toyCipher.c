#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include "toy_functions.h"

int main()
{
    int option, c;
    unsigned int key, temp;
    unsigned char *s_file = NULL, *p_file = NULL, *key_file = NULL, *plaintext = NULL, *ciphertext = NULL, *s = NULL, *sInverse = NULL, *p = NULL, *pInverse = NULL;
    unsigned char *b64_encode = NULL, *b64_decode = NULL, IV, *inputFile = NULL, *outputFile = NULL;
    char chr;
    size_t encode_len, decode_len;
    srand(time(NULL));

    while(1)
    {
        printf("\n\n\t\t----- MENU -----");
        printf("\n1) Generate Key, S and P\n2) Encipher with CTR mode\n3) Decipher with CTR mode\n4) Exit\nSelect an option: ");
        scanf("%d", &option);

        switch(option)
        {
            case 1:     //Generate S, S^-1, P, P^-1 and Key
                generateS();
                s = readS("sBox.txt");
                generateSinv(s);
                savePermutations();
                keyGeneration();
                free(s);    s = NULL;
            break;

            case 2:     //Encipher
                while ((c = getchar()) != '\n' && c != EOF);
                
                printf("\nTextfile of S-box: ");
                s_file = readMessage();
                s = readS(s_file);
                if(s == NULL)   
                    break;

                printf("Textfile of key: ");
                key_file = readMessage();
                key = readKey(key_file);
                if(key == 0)   
                    break;

                printf("Textfile of p: ");
                p_file = readMessage();
                p = readPermutation(p_file);
                if(p == NULL)   
                    break;

                IV = rand()%256;
                printf("IV: 0x%2X", IV);

                printf("\nSelect a file: ");
                inputFile = readMessage();
                if(inputFile == NULL)
                    break;
                
                plaintext = read_file(inputFile, &encode_len);

                ciphertext = counterMode(plaintext, key, s, p, IV, encode_len);
                if(ciphertext == NULL)
                    break;
                b64_encode = base64_encode(ciphertext, encode_len);
                if(b64_encode == NULL)
                    break;

                printf("Output file: ");
                outputFile = readMessage();
                if(outputFile == NULL)
                    break;

                if(write_file(outputFile, b64_encode, strlen(b64_encode)))
                    printf("\nThe file \"%s\" has been saved successfully", outputFile);
                
                free(s_file);       s_file = NULL;
                free(key_file);     key_file = NULL;
                free(p_file);       p_file = NULL;
                free(plaintext);    plaintext = NULL;
                free(ciphertext);   ciphertext = NULL;
                free(s);            s = NULL;
                free(p);            p = NULL;
                free(b64_encode);   b64_encode = NULL;
                free(inputFile);    inputFile = NULL;
                free(outputFile);   outputFile = NULL;
            break;

            case 3:     //Decipher
                while ((c = getchar()) != '\n' && c != EOF);

                printf("\nTextfile of S-box: ");
                s_file = readMessage();
                s = readS(s_file);
                if(s == NULL)    
                    break;

                printf("Textfile of key: ");
                key_file = readMessage();
                key = readKey(key_file);
                if(key == 0)   
                    break;

                printf("Textfile of p: ");
                p_file = readMessage();
                p = readPermutation(p_file);
                if(p == NULL)   
                    break;

                printf("IV: 0x");
                scanf("%X", &temp);
                IV = (unsigned char)temp;
                while ((c = getchar()) != '\n' && c != EOF);

                printf("\nSelect a file: ");
                inputFile = readMessage();
                if(inputFile == NULL)
                    break;

                b64_encode = read_file(inputFile, &encode_len);
                
                ciphertext = base64_decode(b64_encode, &decode_len);
                if(ciphertext == NULL)
                    break;

                plaintext = counterMode(ciphertext, key, s, p, IV, decode_len);    
                if(plaintext == NULL)
                    break;
                
                printf("Output file: ");
                outputFile = readMessage();
                if(outputFile == NULL)
                    break;

                if(write_file(outputFile, plaintext, decode_len))
                    printf("\nThe file \"%s\" has been saved successfully", outputFile);

                free(s_file);       s_file = NULL;
                free(key_file);     key_file = NULL;
                free(p_file);       p_file = NULL;
                free(plaintext);    plaintext = NULL;
                free(ciphertext);   ciphertext = NULL;
                free(sInverse);     sInverse = NULL;
                free(pInverse);     pInverse = NULL;
                free(b64_encode);   b64_encode = NULL;
                free(b64_decode);   b64_decode = NULL;
                free(inputFile);    inputFile = NULL;
                free(outputFile);   outputFile = NULL;
            break;

            case 4:
                return 0;
            break;

            default:
                printf("\nERROR: Select a valid option");
            break;
        }
    }
    return 0;
}