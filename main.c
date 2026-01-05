#include <openssl/conf.h>
#include <openssl/evp.h>
#include <openssl/err.h>
#include <string.h>

#define CIPHERTEXTLENGTH 12

int encrypt(unsigned char *plaintext, int plaintext_len, unsigned char* key, unsigned char* iv, unsigned char* cipherText) { 
    EVP_CIPHER_CTX *ctx;

    int len;
    int ciphertext_len = 0;
    if (!(ctx = EVP_CIPHER_CTX_new())) { 
        printf("error");
        exit(1);
    }

    if (1 != EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv)) { 
        printf("Error");
        exit(1);
    }

    if (1 != EVP_EncryptUpdate(ctx, cipherText, &len, plaintext, plaintext_len)) { 
        printf("error");
        exit(1);
    }
    ciphertext_len += len;

    if (1 != EVP_EncryptFinal_ex(ctx, cipherText + len, &len)) { 
        printf("error");
        exit(1);
    }

    ciphertext_len += len;
    EVP_CIPHER_CTX_free(ctx);
    return ciphertext_len;

}


int decrypt(const char* ciphertext, int cipertextLength, unsigned char *key, unsigned char *iv, unsigned char* plaintext ) { 
    int len;
    int plaintext_len = 0;
    EVP_CIPHER_CTX *ctx;
    if (!(ctx = EVP_CIPHER_CTX_new())) { 
        printf("Error 1");
        exit(1);
    }
    if (1 != EVP_DecryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv))
    { 
        printf("Error 2");
        exit(1);
    }
    if (1 != EVP_DecryptUpdate(ctx, plaintext, &len, ciphertext, cipertextLength)) 
    { 
        printf("Error 3");
        exit(1);
    }
    plaintext_len += len;
    if (1!=EVP_DecryptFinal_ex(ctx, plaintext + len, &len)) 
    { 
        printf("Error 4");
        exit(1);
    }
    plaintext_len += len;
    EVP_CIPHER_CTX_free(ctx);
    return plaintext_len;

}

int main(void) { 
     /* A 256 bit key */
    unsigned char key[] = { 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
                           0x38, 0x39, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35,
                           0x36, 0x37, 0x38, 0x39, 0x30, 0x31, 0x32, 0x33,
                           0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x30, 0x31
                         };

    /* A 128 bit IV */
    unsigned char iv[] = { 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,
                          0x38, 0x39, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35
                        };


    unsigned char *plaintext = (unsigned char*)"The quick brown fox idk mate";

    unsigned char ciphertext[strlen((char*)plaintext) + 16];
    unsigned char decryptedtext[strlen((char*)plaintext) + 16];
    int decryptedtext_len, ciphertext_len;

    ciphertext_len = encrypt(plaintext, strlen((char*)plaintext), key, iv, ciphertext);
    int decrypted_text_len = decrypt(ciphertext, ciphertext_len, key, iv, decryptedtext);
    decryptedtext[decrypted_text_len] = '\0';
    ciphertext[ciphertext_len] = '\0';

    /* Show the decrypted text */
    printf("Original text is\n");
    printf("%s\n", decryptedtext);
    printf("Cipher text is:\n");
    printf("%s\n", ciphertext);



    return 0;


}
