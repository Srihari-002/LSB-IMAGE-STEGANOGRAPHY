
/* 
   NAME        : AMRUTHAPURI SRIHARI
   DATE        : 29/ 09/ 2025
   DESCRIPTION : 

   PROJECT_TITLE: LSB Image Steganography
   --------------------------------------
   What is Steganography?
   -----------------------
   Steganography is a data-hiding technique where secret information is 
   concealed inside another medium (such as images, audio, or video) so 
   that its presence is invisible to observers. In this project, we use 
   the LSB (Least Significant Bit) method to hide data inside BMP images.

   Why LSB Technique?
   ------------------
   - Digital images are made of pixels, and each pixel contains bytes 
     representing colors (RGB).
   - The least significant bit of each byte has very little effect on 
     the overall color value.
   - By replacing these LSBs with secret data bits, we can hide information 
     without visibly altering the image.
   - This makes LSB steganography simple, efficient, and visually undetectable.

   Features of this Project:
       - Encoding:
           * Hides a secret message or file into a BMP image
           * Uses least significant bits of pixel data
           * Validates input/output file formats
           * Ensures secret data size fits inside carrier image

       - Decoding:
           * Extracts the hidden message/file from a stego-image
           * Validates integrity of extracted data
           * Supports recovery of both text and binary data

       - File Handling:
           * Reads and writes 24-bit BMP files
           * Handles headers and pixel data separately
           * Performs error checking for I/O operation

   Applications:
       - Secure data hiding (passwords, confidential text, small files)
       - Digital watermarking (ownership protection of images)
       - Covert communication (hidden messages without raising suspicion)
       - Basic cryptography and information security practice.

   Limitations:
       - Works best with uncompressed BMP images (not JPEG/PNG).
       - Large secret files cannot be hidden if cover image is too small.
       - If image is compressed or altered, hidden data may be lost.

*/

#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "decode.h"
#include "types.h"

// print_usage - display how to use the program
void print_usage(const char *program_name)
{
    printf("Usage: Arguments passed ->\n\n");
    printf("To ENCODE:\n");
    printf("         INFO  : %s -e  <source_file_name>    <secret_file_name> [stego.bmp]\n", program_name);
    printf("         Encode: hide secretfile in source.bmp; optional output stego.bmp (default: stego.bmp)\n\n");
    printf("To DECODE:\n");
    printf("         INFO  : %s -d   <encoded_output_fname>   <output_file_name>\n", program_name);
    printf("         Decode: extract secret into outputfile from stego.bmp\n\n");
}


 OperationType check_operation_type(char *argv)
{
    //step 1 : check the argv is -e or not if yes goto step 2
    //step 2 : return e_encode
    //step 3 : check if argv is -d or not, if yes goto step 4
    //step 4 :return e_decode
    //
    //step 5 : return e_unsupported
        if (argv == NULL)
       {
            printf("ERROR: No operation specified\n");
            return e_unsupported;
        }

        if (strcmp(argv, "-e") == 0)   // encode operation
        {
            return e_encode;
        }
        else if (strcmp(argv, "-d") == 0)  // decode operation
        {
            return e_decode;
        }
        else
        {
            printf("ERROR: Unsupported operation %s\n", argv);
            return e_unsupported;
        }
}


   
int main(int argc,char *argv[])
{
    OperationType ret;
    

    if(argc < 2)
    {
        printf("\nERROR : No operation sepcified(-e or -d)\n");
        print_usage(argv[0]);
        return e_failure;
    }
    
    // checkfor operation type
    ret  = check_operation_type(argv[1]);

    //encoding
    if(ret ==  e_encode)
    {
        if(argc < 4 || argc > 5)
        {
            printf("the arguments count not matched \n");
            print_usage(argv[0]);
            return e_failure;
        }
        printf("\033[1;34m┌─────────────────────────────────┐\033[0m\n");
        printf("\033[1;34m│\033[0m \033[1;32mINFO : Encoding selected\033[0m \033[1;34m       │\033[0m\n");
        printf("\033[1;34m└─────────────────────────────────┘\033[0m\n");
        
        EncodeInfo encInfo;
        if(read_and_validate_encode_args(argv, &encInfo) == e_success)
        {
            printf("INFO : Read and validate executed successfully\n");
            
            if(do_encoding(&encInfo) == e_success)
            {
                //print success message
                printf("-----------------------------------------\n");
                printf("INFO :\033[1;32m[✔]\033[0m Encoding done successfully\n");
                printf("-----------------------------------------\n");
            }
            else
            {
                //print failed  message
                printf("INFO : \033[033m Encoding FAILED...!\033[0m\n");
            }
        }
        else
        {
            //print invalid arguments
            //return e_failure
            printf("ERROR : Invalid arguments for Encoding\n");
            return e_failure;
        }


    }
    else if(ret == e_decode)
    {
        if(argc < 3 || argc > 4)
        {
            printf("the arguments count not matched \n");
            print_usage(argv[0]);
            return e_failure;
        }
        printf("\033[1;34m┌─────────────────────────────────┐\033[0m\n");
        printf("\033[1;34m│\033[0m \033[1;32mINFO : Decoding selected\033[0m \033[1;34m       │\033[0m\n");
        printf("\033[1;34m└─────────────────────────────────┘\033[0m\n");
        
         DecodeInfo decInfo;
        if(read_and_validate_decode_args(argv, &decInfo) == d_success)
        {
            printf("INFO : read and validate executed successfully\n");
            if(do_decoding(&decInfo) == d_success)
            {
                //print success message
                printf("-----------------------------------------\n");
                printf("INFO :\033[1;32m[✔]\033[0m Decoding done successfully\n");
                printf("-----------------------------------------\n");
            }
            else
            {
                // print failed message
                printf("INFO :\033[033m Deoding FAILED...!\033[0m\n");
            }
        }
        else
        {
            //print error msg
            printf("ERROR : Invalid arguments for Decoding\n");
            return d_failure;
        }
        
        
    }
    else
    {
        //print error  msg
        //return e_failue
        printf("ERROR :unspported \n");
        return d_failure;

    }
  
    return 0;
}
