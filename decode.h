#ifndef DECODE_H
#define DECODE_H

/* 
 * Structure to store information required for
 * decoding source Image to secret file 
 * Info about output and intermediate data is
 * also stored
 */

#define MAX_SECRET_BUF_SIZE 1
#define MAX_IMAGE_BUF_SIZE (MAX_SECRET_BUF_SIZE * 8)
#define MAX_FILE_SUFFIX 4

typedef unsigned int uint;

typedef enum
{
    d_success,
    d_failure
} DStatus;


typedef struct _DecodeInfo
{
    /* Source Image info */
    char *src_image_fname;
    FILE *fptr_src_image;
    // uint image_capacity;
    // uint bits_per_pixel;
    char image_data[MAX_IMAGE_BUF_SIZE];

    /* Secret File Info */
    char secret_fname[100];
    FILE *fptr_secret;
    // char extn_secret_file[MAX_FILE_SUFFIX];
    // char secret_data[MAX_SECRET_BUF_SIZE];
    long size_secret_file;

    char secret_file_extn[10];
    uint file_extn_size;

    char magic_string[10];
    uint magic_string_len;

} DecodeInfo;


/* Decoding function prototype */

/* Read and validate Decode args from argv */
DStatus read_and_validate_decode_args(char *argv[], DecodeInfo *decInfo);

/* Perform the decoding */
DStatus do_decoding(DecodeInfo *decInfo);

/* Get File pointers for i/p and o/p files */
DStatus open_files_decoding(DecodeInfo *decInfo);

/* To decode Magic String length*/
DStatus decode_magic_string_len(DecodeInfo *decInfo);

/* to decode Magic String */
DStatus decode_magic_string(const char * data,DecodeInfo *decInfo);

/* Decode secret file extenstion length */
DStatus decode_secret_file_extn_len(DecodeInfo *decInfo);

/* Decode secret file extenstion */
DStatus decode_secret_file_extn(DecodeInfo *decInfo);

/* Decode secret file size */
DStatus decode_secret_file_size(DecodeInfo *decInfo);

/* Decode secret file data*/
DStatus decode_secret_file_data(DecodeInfo *decInfo);

uint decode_size_to_lsb(DecodeInfo *decInfo);

/* Decode a byte into LSB of image data array */
DStatus decode_byte_to_lsb(char *data, char *image_buffer);

#endif
