#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "common.h"






/* Function Definitions */

/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    //printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
   // printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: e_success or e_failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    // Src Image file
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "r");
    // Do Error handling
    if (encInfo->fptr_src_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return e_failure;
    }

    // Secret file
    encInfo->fptr_secret = fopen(encInfo->secret_fname, "r");
    // Do Error handling
    if (encInfo->fptr_secret == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return e_failure;
    }

    // Stego Image file
    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "w");
    // Do Error handling
    if (encInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->stego_image_fname);

    	return e_failure;
    }

    // No failure return e_success
    return e_success;
}

Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //step 1 : check argv[2] is .bmp file or not, if yes goto 2,if not go to step 3
    // step 2 : store into src_imag_fname
    // step 3 :return e_failure 
    if (argv[2] == NULL)
   {
        fprintf(stderr, "ERROR: Source image file not provided.\n");
        return e_failure;
    }

    char *dot = strrchr(argv[2], '.');   // find last dot
    if (dot != NULL && strcmp(dot, ".bmp") == 0)
   {
        encInfo->src_image_fname = argv[2];
    }
    else
   {
        fprintf(stderr, "ERROR: Source image must end with .bmp: %s\n", argv[2]);
        return e_failure;
    }

    
   
     //**** sercet text.txtvalidation ****//

    //step 4 :check argv[3] is .txt file or not , if yes goto step 5,if not goto step 6
    //step 5 : 
               //(i)store the file name into the secret_fname
               //(ii)fetch the extension and store  into the extn_sec_file(strcpy)
    //step 6 : return e_failure        
    
    //encode for the multiple files like .csv, .c, .sh
    if(strstr(argv[3],".txt") || strstr(argv[3],".csv" )|| strstr(argv[3],".c") ||strstr(argv[3],".sh"))
    {
        encInfo->secret_fname = argv[3];

        const char *dot = strrchr(argv[3], '.');
        if (dot)
        {
            strncpy(encInfo->extn_secret_file, dot , MAX_FILE_SUFFIX );
            encInfo->extn_secret_file[MAX_FILE_SUFFIX ] = '\0'; // Ensure null termination
        }
        else
        {
            fprintf(stderr, "ERROR: Secret file has no extension: %s\n", argv[3]);
            return e_failure;
        }
        
    }
    else
    {
       fprintf(stderr, "ERROR: Source image must end with .txt: %s\n", argv[3]);
       return e_failure;
    }
    //step 7 : check arg[4] is != NULL, if yess goto step 8, if no goto step 12
    //step 8 : if yes,go to step 9
    //step 9 : check the file is .bmp or not, if yes goto step 10
    //step 10 :store the filename into the stego_image_fname ,rerturn e_success
    //ste 11 : return e_failure
    //step  12 :store the dafault file name[stego.bmp] into the stego_image_fname
    // return e_succeess

   //step 7 :
   if (argv[4] != NULL)
    {

    char *a = strstr(argv[4], ".bmp");
    
    if(a == NULL)
    {
        printf(".bmp is not present.\n");
        return e_failure;
    }
    else if(*(a + 4) != '\0')
    {
        printf("File name is not valid...!\n");
        return e_failure;
    }
    else if(a == argv[4])
    {
        printf(".bmp is shouldn't present at first...!\n");
        return e_failure;
    }
    else if(strchr(argv[4], ' '))
    {
        printf("pace shouldn't be present...!\n");
        return e_failure;
    }
    else 
    {
        printf("INFO : Source file is present\n");
        encInfo -> stego_image_fname = argv[4];//store the file name
    
        return e_success; 
    }
    
   }
    else
    {
        // step 12
        encInfo->stego_image_fname = "stego.bmp";  //default name
        return e_success;
    }


    

}

uint get_file_size(FILE * fptr_secret)
{
    //step 1 : move the file pointer to the end(fseek)
    //step 2: return by using ftell

    fseek(fptr_secret, 0, SEEK_END);
    return ftell(fptr_secret);  
}
Status check_capacity(EncodeInfo *encInfo)
{
    int src_file_size = get_image_size_for_bmp(encInfo -> fptr_src_image);
    encInfo -> size_secret_file  = get_file_size(encInfo -> fptr_secret);
    
    if(src_file_size > 54 + strlen(MAGIC_STRING) * 8 + 32 + strlen(encInfo -> extn_secret_file) * 8 + 32 +encInfo -> size_secret_file * 8)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }

    
}

Status copy_bmp_header(FILE *src, FILE *dest)
{
     // char image buffer[54]
     //rewind(src)

     //step 1 : read 54 bytes from the src
     //step 2 : write 54 bytes to the dest
     //step 3 : return e_success

     unsigned char header[54];
     rewind(src);

    // Step 1: Read 54 bytes from the source file
    size_t bytes_read = fread(header, sizeof(unsigned char), 54, src);
    if (bytes_read != 54)
    {
        fprintf(stderr, "ERROR: Could not read BMP header. Expected 54 bytes, but read %zu bytes.\n", bytes_read);
        return e_failure;
    }

    // Step 2: Write 54 bytes to the destination file
    size_t bytes_written = fwrite(header, sizeof(unsigned char), 54, dest);
    if (bytes_written != 54)
    {
        fprintf(stderr, "ERROR: Could not write BMP header. Expected to write 54 bytes, but wrote %zu bytes.\n", bytes_written);
        return e_failure;
    }

    // Step 3: Return e_success
    return e_success;
}

Status encode_byte_to_lsb(char data,char *image_buffer)
{
    
    // check if pointer is NULL
    if (image_buffer == NULL)
    {
        return e_failure;
    }
    

   
    for(int i = 0; i < 8 ; i++)
    {
        //step1 : get  the msb bit in data
        int msb =  (data >> (7 - i)) & 1;
        
        //step 2 : clear the losb bit in image_buffer[i]
         image_buffer[i] &= (~1);

        //step 3 :step1 | step2
        image_buffer[i] |= msb;

    }

    return e_success;
}



Status encode_magic_string(const char *magic_string, EncodeInfo *encoInfo)
{
    encode_data_to_image(magic_string,strlen(magic_string),encoInfo ->fptr_src_image,encoInfo -> fptr_stego_image);

}

//encoded data write in the output file
Status encode_data_to_image(const char *data, int size, FILE *src,FILE *dest)
{
    //declare image_buffer[8]
    char image_buffer[8];
    for (int i = 0; i < size; i++)
    {
        //step 1: read 8 byets form the src
        if (fread(image_buffer,1 , 8 ,src) != 8)
        {
            return e_failure;
        } 

        //step 2 : call the byte_to_lsb(data[i],image_buffer)
        if(encode_byte_to_lsb(data[i],image_buffer) != e_success)
        {

            return e_failure;
        }

        //step 3 :write 8 bytes to the dest
        if (fwrite(image_buffer, 1, 8, dest ) != 8)
        {
            return e_failure;
        }
     
    }
    return e_success;
}


Status encode_size_to_lsb(int  data,char *image_buffer)
{
    
    // check if pointer is NULL
    if (image_buffer == NULL)
    {
        return e_failure;
    }

    for(int i = 0; i < 32; i++)
    {
        //step1 : get  the msb bit in data
        char msb =  (data >> (31 - i)) & 1;

        //step 2 : clear the losb bit in image_buffer[i]
        image_buffer[i] = image_buffer[i] & ~1;

        //step 3 :step1 | step2
        image_buffer[i] = image_buffer[i] | msb;
    }

    return e_success;
}



Status encode_secret_file_extn_size(long extn_size, EncodeInfo *encInfo)
{
    char image_buffer[32];
    size_t bytes_read;
    size_t bytes_written;
    //step 1 : read 32 byte from the src_image
    bytes_read = fread(image_buffer, sizeof(char), 32, encInfo->fptr_src_image);
    if (bytes_read != 32) 
    {
        // Could be EOF or error
        return e_failure;
    }
    //step 2 :call a size_to_lsb(extn,size,image_bufffer)
    encode_size_to_lsb(extn_size,image_buffer);

    //step 3 :write 32 bytes to the dest_image
    bytes_written = fwrite(image_buffer,sizeof(char), 32, encInfo ->fptr_stego_image);
    if(bytes_written != 32)
    {
        return e_failure;
    }

    return e_success;
}

Status encode_secret_file_extn(const char *extn,EncodeInfo *encInfo)
{
    encode_data_to_image(extn,strlen(extn),encInfo ->fptr_src_image,encInfo -> fptr_stego_image);//*file pointer src and dest*/);
}

Status encode_secret_file_size(long file_size,EncodeInfo *encInfo)
{
    char image_buffer[32];
    size_t bytes_read;
    size_t bytes_written;


    //step 1 : read 32 bytes from the src
    if(fread(image_buffer, sizeof(char), 32, encInfo -> fptr_src_image) != 32 )
    {
        return e_failure;
    }


    // step 2 : call a size_to_lsb(file_size,image_buffer)
    encode_size_to_lsb(file_size,image_buffer);

    //step 3 : write 32 bytes to the dest
    if(fwrite(image_buffer, sizeof(char), 32, encInfo ->fptr_stego_image) != 32)
    {
        return e_failure;
    }

    return e_success;
}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char data[encInfo ->size_secret_file];
    rewind(encInfo -> fptr_secret);
    //step 1 : read contents from the file
    fread(data, sizeof(char), encInfo -> size_secret_file, encInfo -> fptr_secret);


    encode_data_to_image(data,encInfo -> size_secret_file,encInfo ->fptr_src_image, encInfo ->fptr_stego_image);//* file pointers*//);
    
    return e_success;
    
}

Status  copy_remaining_img_data(FILE *src, FILE *dest)
{
    int ch; 

    if (src == NULL || dest == NULL) 
    {
        return e_failure;
    }

    // Read one byte at a time until EOF
    while ((ch = fgetc(src)) != EOF) 
    {
        if (fputc(ch, dest) == EOF) 
        {
            // Write error
            return e_failure;
        }
    }

    // Optionally check if reading ended because of error
    if (ferror(src)) 
    {
        return e_failure;
    }

    return e_success;
}



Status do_encoding(EncodeInfo *encInfo)
{
    if((open_files(encInfo) )== e_failure)
    {
        //print the error msg
        //return e_failure
        printf("INFO : FILES not opened\n");
        return e_failure;

    }
    else
    {
        //print the success
        printf("INFO : FILES opened successfully\n");
    }


  if(check_capacity(encInfo) == e_failure)
  {
    //print error msg
    //return e_failure
    printf("INFO : The src_file_size is greater , NOT Enoded\n");
    return e_failure;
  }
  else
  {
        //print the  suucesss msg
        printf("INFO : The src_file_size is good to encoding\n");
  }


  if(copy_bmp_header(encInfo -> fptr_src_image, encInfo -> fptr_stego_image) == e_failure)
  {
      //print the error msg
      //return e_failure
      printf("INFO : The bmp header not copied\n");
      return e_failure;
  }
  else
  {
    // print the success msg
    printf("INFO : The Bmp header is copied successfully\n");
  }


  if(encode_magic_string(MAGIC_STRING,encInfo) == e_failure)
  {
    //print the erro msg
    //return e_failure
    printf("INFO : The magic string encoding not done \n");
    return e_failure;
  }
  else
  {
    //print the success msg
    printf("INFO : MAGIC STRING Encoded successfully\n");
  }
  if(encode_secret_file_extn_size(strlen(encInfo -> extn_secret_file),encInfo) == e_failure)
  {
     //print the error msg
     return e_failure;

  }
  else
  {
    //print success msg
    printf("INFO : Encode secret_file_extn_size successfulyy\n");
  }
  if(encode_secret_file_extn(encInfo -> extn_secret_file,encInfo) == e_failure)
  {
    //print the error msg
    printf("INFO : Encode secret_file_extn not done\n ");

    // return e_failure
    return e_failure;

  }
  else
  {
    //print the success msg
    printf("INFO : Encode secret_file_extn successfully\n");
  }

  if(encode_secret_file_size(encInfo ->size_secret_file,encInfo) == e_failure)
  {
    //print the error msg
    printf("INFO : Encode secret_file_size not done\n");

    // return e_failure
    return e_failure;
  }
  else
  {
    //print the success msg
    printf("INFO : Encode secret_file_size succeesfully\n");
  }

  if(encode_secret_file_data(encInfo) == e_failure)
  {
    //print the error msg
    printf("INFO : secret_file_data not Encoded\n");

    //return e_failure
    return e_failure;

  }
  else
  {
    //print thee success msg
    printf("INFO : Encode secret_file_data successfully\n");
  }
   

  if(copy_remaining_img_data(encInfo -> fptr_src_image,encInfo -> fptr_stego_image) == e_failure)
  {
     //print the error msg
     printf("INFO : Remaining_img_data not copied\n");
    //return e_failure
    return e_failure;
  }
  else
  {
    //print thee success msg
    printf("INFO : copied Remaining_img_data successfully\n");

  }
  return e_success;
}

