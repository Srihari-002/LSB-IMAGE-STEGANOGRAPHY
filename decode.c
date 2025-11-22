#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "encode.h"
#include "types.h"
#include "common.h"
#include "decode.h"
#include <stdlib.h>

DStatus read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
   // to validate the input source image file name
    char *a = strstr(argv[2], ".bmp");
    if(a == NULL)
    {
        printf(".bmp is not present.\n");
        return d_failure;
    }
    else if(*(a + 4) != '\0')
    {
        printf("File name is not valid...!\n");
        return d_failure;
    }
    else if(a == argv[2])
    {
        printf(".bmp is shouldn't present at first...!\n");
        return d_failure;
    }
    else if(strchr(argv[2], ' '))
    {
        printf("pace shouldn't be present...!\n");
        return d_failure;
    }
    else
    {
        printf("INFO : Source file is present\n");
        decInfo -> src_image_fname = argv[2]; //store the file name
    }

    // To validate / set the secret/output file name
    if (argv[3] == NULL)
    {
        // No third argument -> use default
        strcpy(decInfo->secret_fname, "DECODED_Data");
        printf("INFO : No output filename provided. Default filename used: %s\n", decInfo->secret_fname);
    }
    else
    {
        // Third argument is provided
        char *dot = strrchr(argv[3], '.');
        if (dot == NULL)
        {
            // No extension
            strcpy(decInfo->secret_fname, argv[3]);
            printf("INFO : Output file name provided: %s\n", decInfo->secret_fname);
        }
        else if (dot == argv[3])
        {
            printf("'.' shouldn't be present at first in output name...\n");
            return d_failure;
        }
        else
        {
            *dot = '\0';  // remove extension
            strcpy(decInfo->secret_fname, argv[3]);
            printf("INFO : Output file name provided (without extension): %s\n", decInfo->secret_fname);
        }
    }

    return d_success;
}
DStatus open_encoded_file(DecodeInfo *decInfo)
{
    
    // Src Image file
    decInfo->fptr_src_image = fopen(decInfo->src_image_fname, "r");
    // Do Error handling
    if (decInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->src_image_fname);

    	return d_failure;
    }
    return d_success;

}

//decode byte to lsb
DStatus decode_byte_to_lsb(char *data, char *image_buffer)
{
    unsigned char ch = 0;
    for(int i = 0; i <= 7; i++)
    {
        ch = (ch << 1) | (image_buffer[i] & 1);
    }
    *data = ch; 

    return d_success;
}
DStatus decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    //check the magic_string is encoded or not
    if (magic_string == NULL || decInfo == NULL || decInfo->fptr_src_image == NULL) 
    {
        fprintf(stderr, "ERROR: Invalid input to decode_magic_string\n");
        return d_failure;
    }

    // Skip BMP header
    if (fseek(decInfo->fptr_src_image, 54, SEEK_SET) != 0) 
    {
        fprintf(stderr, "ERROR: fseek failed in decode_magic_string\n");
        return d_failure;
    }
    //find string length
    size_t len = strlen(magic_string);
    char *decoded_str = malloc(len + 1);
    if (decoded_str == NULL) 
    {
        fprintf(stderr, "ERROR: Memory allocation failed\n");
        return d_failure;
    }

    for (size_t i = 0; i < len; i++) 
    {
        unsigned char decoded_char;
        char buffer[8];

        // Read 8 bytes into buffer
        if (fread(buffer, 1, 8, decInfo->fptr_src_image) != 8) 
        {
            fprintf(stderr, "ERROR: Unable to read 8 bytes for magic string decoding at pos %zu\n", i);
            free(decoded_str);
            return d_failure;
        }

        // Decode using buffer
        if (decode_byte_to_lsb(&decoded_char, buffer) != d_success) 
        {
            fprintf(stderr, "ERROR: decode_byte_from_lsb failed at magic string pos %zu\n", i);
            free(decoded_str);
            return d_failure;
        }
        //store the string
        decoded_str[i] = (char)decoded_char;
    }

    decoded_str[len] = '\0';
   //compare the magic_string matched to the encoded magic or not
    if (strcmp(decoded_str, magic_string) != 0)
    {
        fprintf(stderr, "ERROR: Magic string mismatch (expected \"%s\", got \"%s\")\n",
                magic_string, decoded_str);
        free(decoded_str);
        return d_failure;
    }

    printf("INFO : Magic string matched successfully: %s\n", decoded_str);
    free(decoded_str);
    return d_success;
}

//size to lsb
uint decode_size_to_lsb(DecodeInfo *decInfo)
{
    char buffer[32];
    uint size = 0;
    fread(buffer, 1, 32, decInfo -> fptr_src_image); 
    for(int i = 0; i <= 31; i++)
    {
        uint bit = buffer[i] & 1;
        size = (size << 1) | bit;
    }

    return size;
}
//decode secret file extn size
DStatus decode_secret_file_extn_size(DecodeInfo *decInfo)
{
    //store the size
    decInfo -> file_extn_size = decode_size_to_lsb(decInfo);

    printf("INFO : Decoded secret file entension length = %u\n", decInfo -> file_extn_size);
    return d_success;
}

//decode secret file extn
DStatus decode_secret_file_extn( DecodeInfo *decInfo)
{

    char buffer[8];
    for(int i = 0; i < decInfo -> file_extn_size; i++)
    {
        fread(buffer, 1, 8, decInfo -> fptr_src_image); 
        decode_byte_to_lsb(&decInfo -> secret_file_extn[i], buffer);
    }
    decInfo -> secret_file_extn[decInfo -> file_extn_size] = '\0';

    printf("INFO : Decoded Secret file extension is %s\n", decInfo -> secret_file_extn);
    return d_success;
     
}

DStatus decode_secret_file_size(DecodeInfo *decInfo)
{
    //
    decInfo -> size_secret_file = (long)decode_size_to_lsb(decInfo);

    printf("INFO : Decoded secret file size = %ld\n", decInfo -> size_secret_file);
    return d_success;
}


//decode secret file data 
DStatus decode_secret_file_data(DecodeInfo *decInfo)
{
    decInfo -> fptr_secret = fopen(decInfo -> secret_fname, "w");
    //check the file openned or not
    if(decInfo -> fptr_secret == NULL)
    {
        perror("\033[1;33mfopen\033[0m");
        return d_failure;
    }

    unsigned char ch;
    char buffer[8];
    for(int i = 0; i < decInfo -> size_secret_file; i++)
    {

        fread(buffer, 1, 8, decInfo -> fptr_src_image); 
        decode_byte_to_lsb((char *)&ch, buffer);
        fwrite(&ch, 1, 1, decInfo -> fptr_secret);
    }
    // close the  file secreT_fname
    fclose(decInfo -> fptr_secret);
    
    return d_success;
}


// decoding 
DStatus do_decoding(DecodeInfo *decInfo)
{
    //open file
    if((open_encoded_file(decInfo) )== d_failure)
    {
        //print the error msg
        //return d_failure
        printf("INFO : FILES not opened\n");
        return d_failure;

    }
    else
    {
        //print the success
        printf("INFO : FILES opened successfully\n");
    }

    //decode magic string
    if(decode_magic_string(MAGIC_STRING,decInfo) == d_failure)
   {
        //print the erro msg
        //return d_failure
        printf("INFO : The magic string not MATCHED \n");
        return d_failure;
    }
    else
    {
        //print the success msg
        printf("INFO : Decode MAGIC STRING successfully\n");
    }  
    
    //decode secret file etxn size
    if (decode_secret_file_extn_size(decInfo) == d_failure)
    {
        printf("INFO:Decode secret file extension size is FAILED\n");
        return d_failure;
    }
    else
    {
        printf("INFO : Decode secret file extension size successfully\n");
    }
    
    //decode secret file extn
    if (decode_secret_file_extn(decInfo) == d_failure)
    {
        printf("INFO:Decode secret file extension is FAILED\n");
        return d_failure;
    }
    else
    {
        printf("INFO : Decode secret file extension successfully\n");
    }

    //strcat(decInfo -> secret_fname, ".");
    strcat(decInfo -> secret_fname, decInfo -> secret_file_extn);

    //decode secret file size
    if(decode_secret_file_size(decInfo) == d_failure)
    {
        printf("Secret file size\n\n\n%ld\n", decInfo -> size_secret_file);
        printf("INFO : Decode secret file size is failed...\033[0m\n");
        return d_failure;
    }
    else
    {
        printf("INFO : Decode  secret file size succeesfully\n");
    }
    

    //decode secret file data
    if(decode_secret_file_data(decInfo) == d_failure)
    {
        printf("INFO : Decode secret file data is failed...\033[0m\n");
        return d_failure;
    }
    else
    {
        printf("INFO : Decode secret file data successfully \n");
    }

    //close the src_image_fname
    fclose(decInfo -> fptr_src_image);
    

    return d_success;
}