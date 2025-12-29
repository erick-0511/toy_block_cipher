#include "toy_functions.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>

void generateS()
{
    int i=0, flag;
    unsigned char s[16], j;
    FILE *file = fopen("sBox.txt", "w");
    if(!file)
    {
        printf("\nError with the textfile \"sBox.txt\"");
        return;
    }
    
    while(i<16)
    {
        flag = 0;
        j = rand()%16;
        for(int k=0; k<i; k++)
            if(s[k] == j)
            {
                flag = 1;
                break;
            }
        if(!flag)
        {
            s[i] = j;
            i++;
        }
    }

    fprintf(file, "z   |");
    for(int i=0; i<16; i++)
        fprintf(file, " %X", i);
    fprintf(file, "\n");
    fprintf(file, "S(z)|");
    for(int i=0; i<16; i++)
        fprintf(file, " %X", s[i]);
    printf("\nS(z) has been saved as \"sBox.txt\"");
    fclose(file);

    return;
}

void keyGeneration()
{
    unsigned int key_part;
    unsigned int key = 0;

    for(int i=0; i<4; i++)
    {
        key_part = rand()%256;
        key = (key<<8) | key_part;
    }
    
    FILE *key_file = fopen("key.txt", "w");
    if(!key_file)
    {
        printf("\nError with keyGeneration()");
        return;
    }

    fprintf(key_file, "0x%X", key);
    printf("\nKey has been saved as \"key.txt\"");
    fclose(key_file);
    return;
}

void generateSinv(unsigned char *s)
{
    unsigned char sInv[16];
    for(int i=0; i<16; i++)
        sInv[s[i]] = i;

    FILE *file = fopen("sInverse.txt", "w");
    if(!file)
    {
        printf("\nError with the textfile: \"sInverse.txt\"");
        return;
    }

    fprintf(file, "S(z)  |");
    for(int i=0; i<16; i++)
        fprintf(file, " %X", i);
    fprintf(file, "\n");
    fprintf(file, "S-1(z)|");
    for(int i=0; i<16; i++)
        fprintf(file, " %X", sInv[i]);
    printf("\nS-1(z) has been saved as \"sInverse.txt\"");
    fclose(file);
}

unsigned char *generatePermutation()
{
    int i=0, flag;
    unsigned char j;
    unsigned char *p = NULL;
    p = (unsigned char *)malloc(9*sizeof(unsigned char));
    
    while(i<8)
    {
        flag = 0;
        j = rand()%8 + 1;
        for(int k=0; k<i; k++)
            if(p[k] == j)
            {
                flag = 1;
                break;
            }
        if(!flag)
        {
            p[i] = j;
            i++;
        }
    }
    p[8] = '\0';
    return p;
}

unsigned char *readS(unsigned char *file_name)
{
    char buffer[100];
    unsigned char *s = NULL;
    FILE *file = fopen(file_name, "r");
    if(!file)
    {
        printf("\nError with the textfile: %s", file_name);
        return s;
    }
    s = (unsigned char *)malloc(17*sizeof(unsigned char));
    fgets(buffer, sizeof(buffer), file);
    fgets(buffer, sizeof(buffer), file);
    char *value = strtok(buffer, " ");
    value = strtok(NULL, " ");

    for(int i=0; i<16 && value != NULL; i++)
    {
        sscanf(value, "%X", &s[i]);
        value = strtok(NULL, " ");
    }
    s[16] = '\0';

    fclose(file);
    return s;
}

unsigned int readKey(unsigned char *file_name)
{
    char buffer[30];
    unsigned int key = 0;
    FILE *file = fopen(file_name, "r");
    if(!file)
    {
        printf("\nError with the textfile: %s", file_name);
        return key;
    }

    fgets(buffer, sizeof(buffer), file);
    char *value = strtok(buffer, "x");
    value = strtok(NULL, " ");
    sscanf(value, "%X", &key);

    fclose(file);
    return key;
}

unsigned char *readMessage()
{
    int c, n=0;
    unsigned char *message = NULL;

    while((c=getchar()) != '\n' && c != EOF)
    {
        message = realloc(message, (n+1)*sizeof(unsigned char));
        if(message == NULL)
            return NULL;
        message[n] = (unsigned char)c;
        n++;
    }
    if(n==0)
        return NULL;

    message = realloc(message, (n+1)*sizeof(unsigned char));
    if(message == NULL)
            return NULL;
    message[n] = '\0';

    return message;
}

unsigned char toy_cipher(unsigned char block_plaintext, unsigned int key, unsigned char *s, unsigned char *p)
{
    unsigned int keyArray[4];
    for(int i=0; i<4; i++)
        keyArray[i] = (key>>(24-(8*i)))&0xFF;

    for(int i=0; i<3; i++)
    {
        block_plaintext ^= keyArray[i];
        block_plaintext = substitution(block_plaintext, s);
        block_plaintext = bitPermutation(p, block_plaintext);
    }
    unsigned char c = block_plaintext ^ keyArray[3];
    return c;
}

unsigned char substitution(unsigned char block, unsigned char *s)
{
    unsigned char fourMSB = block>>4;
    unsigned char fourLSB = block&0xF;

    unsigned char subHigh = s[fourMSB];
    unsigned char subLow = s[fourLSB];

    unsigned char result = (subHigh<<4) | subLow;

    return result;
}

unsigned char bitPermutation(unsigned char *p, unsigned char data)
{
    unsigned char result = 0, nbit;
    for(int i=0; i<8; i++)
    {
        nbit = (data>>(8-p[i]))&1;
        result = (result<<1) | (nbit);
    }
    return result;
}

void printBinary(unsigned char data)
{
    for(int i=7; i>=0; i--)
        printf("%d", (data>>i)&1);
}

unsigned char *inverse_permutation(unsigned char *p)
{
    unsigned char *pInverse = (unsigned char *)malloc(9*sizeof(unsigned char));
    for(int i=0; i<8; i++)
        pInverse[p[i]-1] = i+1;

    return pInverse;
}

void savePermutations()
{
    unsigned char *p = NULL, *pInverse = NULL;
    p = generatePermutation();
    pInverse = inverse_permutation(p);

    FILE *file = fopen("permutation.txt", "w");
    if(!file)
    {
        printf("\nError with \"permutation.txt\"");
        return;
    }
    fprintf(file, "P:");
    for(int i=0; i<8; i++)
        fprintf(file, " %d", p[i]);
    
    printf("\nP and P^(-1) have been saved as \"permutation.txt\"");
    fclose(file);

    file = fopen("inversePermutation.txt", "w");
    if(!file)
    {
        printf("\nError with \"inversePermutation.txt\"");
        return;
    }
    
    fprintf(file, "P^(-1):");
    for(int i=0; i<8; i++)
        fprintf(file, " %d", pInverse[i]);

    printf("\nP and P^(-1) have been saved as \"inversePermutation.txt\"");
    fclose(file);

    return;
}

unsigned char *readPermutation(unsigned char *file_name)
{
    unsigned char buffer[30], *p = NULL;
    
    FILE *file = fopen(file_name, "r");
    if(!file)
    {
        printf("\nError with the textfile: %s", file_name);
        return p;
    }
    p = (unsigned char *)malloc(9*sizeof(unsigned char));
    fgets(buffer, sizeof(buffer), file);
    char *value = strtok(buffer, " ");
    for(int i=0; i<8; i++)
    {
        value = strtok(NULL, " ");
        sscanf(value, "%d", &p[i]);
    }
    p[8] = '\0';
    fclose(file);

    return p;
}

unsigned char *readInversePermutation(unsigned char *file_name)
{
    unsigned char buffer[30], *pInverse = NULL;

    FILE *file = fopen(file_name, "r");
    if(!file)
    {
        printf("\nError with the textfile: %s", file_name);
        return pInverse;
    }
    pInverse = (unsigned char *)malloc(9*sizeof(unsigned char));
    fgets(buffer, sizeof(buffer), file);
    fgets(buffer, sizeof(buffer), file);
    char *value = strtok(buffer, " ");
    for(int i=0; i<8; i++)
    {
        value = strtok(NULL, " ");
        sscanf(value, "%d", &pInverse[i]);
    }
    pInverse[8] = '\0';
    fclose(file);

    return pInverse;
}

unsigned char decryption_toy_cipher(unsigned char block_ciphertext, unsigned int key, unsigned char *sInverse, unsigned char *pInverse)
{
    unsigned int keyArray[4];

    for(int i=0; i<4; i++)
        keyArray[i] = (key>>(24-(8*i)))&0xFF;

    unsigned char block_plaintext = block_ciphertext ^ keyArray[3];
    for(int i=2; i>=0; i--)
    {
        block_plaintext = bitPermutation(pInverse, block_plaintext);
        block_plaintext = substitution(block_plaintext, sInverse);
        block_plaintext ^= keyArray[i];
    }
    return block_plaintext;
}

unsigned char *counterMode(unsigned char *data, unsigned int key, unsigned char *s, unsigned char *p, unsigned char IV, size_t len)
{
    unsigned char *result = NULL;
    result = (unsigned char *)malloc((len+1)*sizeof(unsigned char));
    if(result == NULL)
    {
        printf("\nError: Memory allocation failed");
        return result;
    }

    for(int i=0; i<len; i++)
    {
        result[i] = data[i] ^ toy_cipher(IV, key, s, p);
        IV++;
    }
    result[len] = '\0';
    return result;
}

unsigned char *base64_encode(unsigned char *data, size_t data_len)
{
    unsigned char base64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    int index = 0, output_size = 4 * ((data_len+2)/3);
    
    unsigned char *output = (unsigned char *)malloc((output_size+1)*sizeof(unsigned char));
    if(output == NULL)
    {
        printf("\nError: Memory allocation failed");
        return output;
    }

    for(int i=0; i<data_len; i+=3)
    {
        unsigned char byte1 = data[i];
        unsigned char byte2 = (i+1 < data_len) ? data[i+1] : 0;
        unsigned char byte3 = (i+2 < data_len) ? data[i+2] : 0;

        unsigned int group24bits = (byte1<<16) | (byte2<<8) | byte3;

        output[index++] = base64[(group24bits>>18)&0x3F];
        output[index++] = base64[(group24bits>>12)&0x3F];
        output[index++] = base64[(group24bits>>6)&0x3F];
        output[index++] = base64[group24bits&0x3F];
    }

    if(data_len%3 == 1)
    {
        output[output_size-1] = '=';
        output[output_size-2] = '=';
    }
    else if(data_len%3 == 2)
        output[output_size-1] = '=';

    output[output_size] = '\0';
    return output;
}   

unsigned char *base64_decode(unsigned char *data, size_t *decode_len)
{
    unsigned char base64[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
    int index = 0, padding = 0, data_len = strlen(data), output_size = (data_len*3)/4;

    if(data_len>0 && data[data_len-1]=='=')
    {
        output_size--;
        if(data_len>1 && data[data_len-2]=='=')
            output_size--;
    }

    unsigned char *output = (unsigned char *)malloc((output_size+1)*sizeof(unsigned char));
    if(output == NULL)
    {
        printf("\nError: Memory allocation failed");
        return output;
    }

    for(int i=0; i<data_len; i+=4)
    {
        unsigned int values[4];
        for(int j=0; j<4; j++)
        {
            if(i+j >= data_len)
            {
                values[j] = 0;
                padding++;
                continue;
            }

            unsigned char c = data[i+j];
            if(c == '=')
            {
                values[j] = 0;
                padding++;
                continue;
            }

            values[j] = 0;
            for(int k=0; k<64; k++)
            {
                if(base64[k] == c)
                {
                    values[j] = k;
                    break;
                }
            }
        }
        unsigned int group24bits = (values[0]<<18) | (values[1]<<12) | (values[2]<<6) | values[3];
        if(padding < 3) output[index++] = (group24bits>>16)&0xFF;
        if(padding < 2) output[index++] = (group24bits>>8)&0xFF;
        if(padding < 1) output[index++] = group24bits&0xFF;

        padding = 0;
    }
    output[output_size] = '\0';
    *decode_len = output_size;
    return output;
}

unsigned char *read_file(unsigned char *filename, size_t *size)
{
    FILE *file = fopen(filename, "rb");
    if(!file)
    {
        printf("\nError with file \"%s\"", filename);
        return NULL;
    }

    fseek(file, 0, SEEK_END);
    size_t size_file = ftell(file);
    rewind(file);

    if(file <= 0)
    {
        fclose(file);
        unsigned char *empty = (unsigned char *)malloc(1);
        empty[0] = '\0';
        return empty;
    }

    unsigned char *buffer = (unsigned char *)malloc(size_file);
    if(!buffer)
    {
        printf("\nError: Memory allocation failed");
        fclose(file);
        return NULL;
    }

    size_t readBytes = fread(buffer, 1, size_file, file);
    fclose(file);

    if(readBytes != (size_t)size_file)
    {
        printf("\nError: Can't read the file");
        return NULL;
    }

    *size = size_file;
    return buffer;
}

int write_file(unsigned char *filename, unsigned char *text, size_t size)
{
    if(!text)
        return 0;

    FILE *file = fopen(filename, "wb");
    if(!file)
    {
        printf("\nError with the file \"%s\"", filename);
        return 0;
    }

    size_t written = fwrite(text, 1, size, file);
    fclose(file);

    return (written == size);
}