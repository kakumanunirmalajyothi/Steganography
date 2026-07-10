#ifndef DECODE_H
#define DECODE_H
#include"common.h"
typedef struct DecodeInfo
{
    char *output_image_fname;   
    FILE *output_image_fptr; 

    char secret_extn[10];  
    int secret_extn_size;

    char secret_filename[30];
    FILE*secret_filename_fptr;

    int secret_file_size;
}DecodeInfo;

Status validate_decode_args(char *argv[], DecodeInfo *decInfo);
Status do_decoding(char *argv[], DecodeInfo *decInfo);
Status open_img_files(DecodeInfo *decInfo);
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo);
Status decode_secret_file_extn(DecodeInfo *decInfo);
Status decode_secret_file_data(DecodeInfo *decInfo);
char decode_1byte_to_lsb(char *buffer_8);
int decode_4byte_to_lsb(char *buffer_32);
Status decode_secret_file_size(DecodeInfo *decInfo);
#endif