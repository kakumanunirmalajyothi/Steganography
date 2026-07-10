#include <stdio.h>
#include "decode.h"
#include<string.h>
#include"common.h"

Status validate_decode_args(char *argv[], DecodeInfo *decInfo)
{
    //validate output file
    
    int len = strlen(argv[2]);

    if (len < 4 || strcmp(argv[2] + len - 4, ".bmp") != 0)
    {
        printf("Error: Output file must be .bmp\n");
        return failure;
    }

    decInfo->output_image_fname = argv[2];
    
    decInfo->output_image_fptr = fopen(decInfo->output_image_fname, "rb");
    if (decInfo->output_image_fptr== NULL)
    {
        printf("Error: File does not exist\n");
        return failure; // failure
    }
    fclose(decInfo->output_image_fptr);

    char filename[] = "decode_secret";
    char stored_name[30];

    if (filename == NULL || strlen(filename) == 0)
    {
        printf("ERROR: Invalid filename\n");
        return failure;
    }

    strcpy(stored_name, filename);

    char *dot = strrchr(stored_name, '.');

    if (dot != NULL)
    {
        *dot = '\0';   // Remove extension
    }
    else
    {
        printf("No extension found\n");
    }

    printf("Filename without extension = %s\n", stored_name);

    return success;
}
Status do_decoding(char *argv[], DecodeInfo *decInfo)
{
    printf("INFO: Starting decoding process\n");

    if (open_img_files(decInfo) == failure)
    {
        return failure;
    }

    if (decode_magic_string(MAGIC_STRING, decInfo) == failure)
    {
        return failure;
    }

    if (decode_secret_file_extn(decInfo) == failure)
    {
        return failure;
    }
    if (decode_secret_file_size(decInfo) == failure)
    {
        return failure;
    }
    if (decode_secret_file_data(decInfo) == failure)
    {
        return failure;
    }

    fclose(decInfo->output_image_fptr);
    fclose(decInfo->secret_filename_fptr);

    return success;
}
Status open_img_files(DecodeInfo *decInfo)
{
    decInfo->output_image_fptr = fopen(decInfo->output_image_fname, "rb");

    if (decInfo->output_image_fptr == NULL)
    {
    	printf("ERROR: Unable to open file\n");
    	return failure;
    }
    printf("INFO: Output file created successfully\n");

    return success;
}
Status decode_magic_string(const char *magic_string, DecodeInfo *decInfo)
{
    printf("INFO: Decoding magic string\n");

    int len = strlen(magic_string);
    char str[20];
    char buffer_8[8];

    //move file offset to 54th byte
    fseek(decInfo->output_image_fptr , 54 , SEEK_SET);

    for(int i = 0; i < len; i++)
    {
        // read 8 bytes from encoded image file
        if(fread(buffer_8, 1, 8, decInfo->output_image_fptr) != 8)
        {
            return failure;
        }
        // Decode one character from 8 bytes using LSB decoding
        str[i] = decode_1byte_to_lsb(buffer_8);
    }
    str[len] = '\0';
    if(strcmp(str , MAGIC_STRING)!=0)
    {
        printf("ERROR: Magic string mismatch\n");
        return failure;
    }
    return success;
    printf("INFO: Magic string matched\n");
}

Status decode_secret_file_extn(DecodeInfo *decInfo)
{
    printf("INFO: Decoding secret file extension size\n");

    char buffer_8[8];
    char buffer_32[32];

    // Read 32 bytes from encoded image file
    if(fread(buffer_32, 1, 32, decInfo->output_image_fptr) != 32)
    {
        return failure;
    }
    // Decode 4-byte extension size from LSBs
    decInfo->secret_extn_size = decode_4byte_to_lsb(buffer_32);

    printf("INFO: Decoding secret file extension\n");

    for(int i = 0; i < decInfo->secret_extn_size; i++ )
    {
        // Read 8 bytes from encoded image
        if(fread(buffer_8, 1, 8, decInfo->output_image_fptr) != 8)
        {
            return failure;
        }
        // Decode one character from 8 bytes and store it
        decInfo->secret_extn[i] = decode_1byte_to_lsb(buffer_8);
    }
    decInfo->secret_extn[decInfo->secret_extn_size] = '\0';

    // Copy default decoded file name
    strcpy(decInfo->secret_filename, "decoded");  //decoded file name

    // Append decoded extension to file name
    strcat(decInfo->secret_filename, decInfo->secret_extn);
    
    decInfo->secret_filename_fptr = fopen(decInfo->secret_filename, "wb");
    if(decInfo->secret_filename_fptr == NULL)
    {
        printf("ERROR: Unable to create secret file\n");
        return failure; // failure
    }
   
    return success;
}
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    printf("INFO: Decoding secret file data\n");

    char buffer_8[8];
    char ch;

    // Decode secret file data 
    for(int i = 0; i < decInfo->secret_file_size; i++)
    {
        // Read 8 bytes from encoded image file
        if(fread(buffer_8, 1, 8, decInfo->output_image_fptr) != 8)
        {
            return failure;
        }
        // Decode one character from 8 bytes using LSB decoding
        ch = decode_1byte_to_lsb(buffer_8);

        // Write decoded character into secret output file
        if(fwrite(&ch, 1, 1, decInfo->secret_filename_fptr) != 1)
        {
            return failure;
        }
    }

    return success;
}
char decode_1byte_to_lsb(char *buffer_8)
{
    char data = 0;

    for(int i = 0; i < 8; i++)
    {
        data = data << 1;  // Left shift data by 1 bit

        data = data | (buffer_8[i] & 1);   // Extract LSB from image byte and store it in data
    }

    return data;
}
int decode_4byte_to_lsb(char *buffer_32)
{
    int data = 0;

    for(int i = 0; i < 32; i++)
    {
        data = data << 1;    // Left shift data by 1 bit

        data = data | (buffer_32[i] & 1);    // Extract LSB from image byte and store it in data
    }

    return data;
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{
    printf("INFO: Decoding secret file size\n");

    char buffer_32[32];

    // Read 32 bytes from encoded image file
    if(fread(buffer_32, 1, 32, decInfo->output_image_fptr) != 32)
    {
        return failure;
    }

    // Decode 4-byte secret file size from LSBs
    decInfo->secret_file_size = decode_4byte_to_lsb(buffer_32);

    return success;
    
}