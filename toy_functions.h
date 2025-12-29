#ifndef TOY_FUNCTIONS_H
#define TOY_FUNCTIONS_H
#include <sys/types.h>

/*
void generateS()
Input: Without parameters
Output: Void
Observations: The function generates a text file with S
*/
void generateS();

/*
void keyGeneration()
Input: Without parameters
Output: Void
Observations: The function generates a text file with key in hexadecimal
*/
void keyGeneration();

/*
void generateSinv(unsigned char *s)
Input: unsigned char *s a substitution box
Output: Void
Observations: The function generates a text file with S inverse
*/
void generateSinv(unsigned char *s);

/*
unsigned char *generatePermutation()
Input: Without parameters
Output: unsigned char *
Observations: The function returns a permutation p with |p| = 8
*/
unsigned char *generatePermutation();

/*
unsigned char *readS(char *file_name)
Input: unsigned char *file_name a name of the text file with S
Output: unsigned char *
Observations: The function returns a substitution box
*/
unsigned char *readS(unsigned char *file_name);

/*
unsigned int readKey(unsigned char *file_name)
Input: unsigned char *file_name a name of the text file with key
Output: int
Observations: The function returns a secret key
*/
unsigned int readKey(unsigned char *file_name);

/*
unsigned char *readMessage()
Input: Without parameters
Output: unsigned char *
Observations: The function returns a text entered by the user
*/
unsigned char *readMessage();

/*
unsigned char toy_cipher(unsigned char block_plaintext, unsigned int key, unsigned char *s, unsigned char *p);
Input: unsigned char block_plaintext a block of plaintext, unsigned int key a secret key k=k0 k1 k2 k3, and unsigned char *s a substitution box, 
    and unsigned char *p a permutation
Output: unsigned char
Observations: The function returns a block of ciphertext
*/
unsigned char toy_cipher(unsigned char block_plaintext, unsigned int key, unsigned char *s, unsigned char *p);

/*
unsigned char substitution(unsigned char block, unsigned char *s);
Input: unsigned char block a block of plaintext/ciphertext, unsigned char *s a substitution box
Output: unsigned char
Observations: The function returns a block with a bit substitution
*/
unsigned char substitution(unsigned char block, unsigned char *s);

/*
unsigned char bitPermutation(int *permutation, unsigned char data);
Input: unsigned char *p a permutation, unsigned char data a block of data
Output: unsigned char
Observations: The function returns a block with a bit permutation
*/
unsigned char bitPermutation(unsigned char *p, unsigned char data);

/*
void printBinary(unsigned char data);
Input: unsigned char data a value to print in binary
Output: void
Observations: The function prints data in pinary
*/
void printBinary(unsigned char data);

/*
unsigned char *inverse_permutation(unsigned char *p)
Input: unsigned char *p a permutation with |p| = 8
Output: unsigned char *
Obervations: The function returns a inverse permutation
*/
unsigned char *inverse_permutation(unsigned char *p);

/*
void savePermutations();
Input: Without parameters
Output: void
Observations: The function save p and p^(-1) in a text file
*/
void savePermutations();

/*
unsigned char *readPermutation(unsigned char *file_name)
Input: unsigned char *file_name a name of the text file with the permutation P.
Output: unsigned char *
Observations: The function returns permutation P (in text file) or inverse permutation (in text file)
*/
unsigned char *readPermutation(unsigned char *file_name);

/*
unsigned char decryption_toy_cipher(unsigned char block_ciphertext, unsigned int key, unsigned char *sInverse, unsigned char *pInverse)
Input: unsigned char block_ciphertext a block of ciphertext, unsigned int key a secret key, unsigned char *sInverse a inverse S-Box,
    and unsigned char *pInverse a inverse permutation
Output: unsigned char
Observations: The functions returns a block of plaintext
*/
unsigned char decryption_toy_cipher(unsigned char block_ciphertext, unsigned int key, unsigned char *sInverse, unsigned char *pInverse);

/*
unsigned char *counterMode(unsigned char *data, unsigned int key, unsigned char *s, unsigned char *p, unsigned char IV)
Input: unsigned char *data a data, unsigned int key a secret key, unsigned char *s a S-Box, and unsigned char *p a permutation, IV a Initilization vector
    and int len a length of data
Output: C a ciphertext
Observations: The function returns a ciphertext/plaintext
*/
unsigned char *counterMode(unsigned char *data, unsigned int key, unsigned char *s, unsigned char *p, unsigned char IV, size_t len);

/*
unsigned char *base64_encode(unsigned char *data)
Input: unsigned char *data a text that will be encoded in base64 and int data_len a length of data
Output: unsigned char *
Observations: The function returns a base64 encoded text
*/
unsigned char *base64_encode(unsigned char *data, size_t data_len);

/*
unsigned char *base64_decode(unsigned char *data)
Input: unsigned char *data a text that will be decoded and int data_len a length of data
Output: unsigned char *
Observations: The function returns a decoded text
*/
unsigned char *base64_decode(unsigned char *data, size_t *decode_len);

/*
unsigned char *read_file(unsigned char *filename, int *size)
Input: unsigned char *filename a name of the file to encipher or decipher and int *size a size of
    the file
Output: unsigned char *
Observations: The function returns the content of the file and the size of the file
*/
unsigned char *read_file(unsigned char *filename, size_t *size);

/*
int write_file(unsigned char *filename)
Input: unsigned char *filename a name of the file where ciphertext/plaintext is saved, unsigned char * text
    a text in base64 or plaintext and int size a size of the text
Output: int
Observations: The function return 0 or 1
*/
int write_file(unsigned char *filename, unsigned char *text, size_t size);

#endif