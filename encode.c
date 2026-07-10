#include <stdio.h>
#include "encode.h"
//#include "types.h"
#include"common.h"
#include<string.h>
/* Get image size
 * Input: Image file ptr
 * Output: width * height * bytes per pixel (3 in our case)
 * Description: In BMP Image, width is stored in offset 18,
 * and height after that. size is 4 bytes
 */
Opr_type check_operation(char *option)
{
    if(strcmp(option,"-e")==0)
    {
        printf("Selected Encoding\n");
        printf("-------------------------------ENCODING-----------------------------\n");
        return encode;
    }
    else if(strcmp(option,"-d")==0)
    {
        printf("Selected Decoding\n");
        printf("-------------------------------DECODING-----------------------------\n");
        return decode;
    }
    else
    {
        printf("ERROR: Unsupported Operation\n");
        return unsupported;
    }
}
Status validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    //validate source file
    printf("INFO: Validating encode arguments\n");

    int len = strlen(argv[2]);

    // Check extension length and ".bmp"
    if (len < 5 || strcmp(argv[2] + len - 4, ".bmp") != 0)
    {
        printf("ERROR: Source image should be .bmp file\n");
        printf("Read and validate is not successfully done\n");
        return failure; // failure
    }
    encInfo->src_image_fname = argv[2];
    // Check file existence
    
    encInfo->src_image_fptr = fopen(encInfo->src_image_fname, "rb");
    if (encInfo->src_image_fptr == NULL)
    {
        printf("Error: File does not exist\n");
        printf("Read and validate is not successfully done\n");
        return failure; // failure
    }

    fclose(encInfo->src_image_fptr );

    if(argv[3] == NULL)
    {
        printf("ERROR: Secret file not provided\n");
        return failure;
    }
    
    //validate secret file
    
    int len1 = strlen(argv[3]);

    //check extension length and extension
    if (!((len1 >= 4 && strcmp(argv[3] + len1 - 4, ".txt") == 0) ||
        (len1 >= 2 && strcmp(argv[3] + len1 - 2, ".c") == 0) ||
        (len1 >= 4 && strcmp(argv[3] + len1 - 4, ".cpp") == 0)))
    {
        printf("Error: secret File  must be .txt, .c or .cpp\n");
        printf("Read and validate is not successfully done\n");
        return failure;
    }
    encInfo->secret_fname = argv[3];

    // extract + store extension
    char *dot = strrchr(argv[3], '.');
    if (dot == NULL)
    {
        printf("Error: Invalid file name\n");
        return failure;
    }
    strcpy(encInfo->secret_extn, dot);

    // Check file existence
    encInfo->secret_fptr = fopen(encInfo->secret_fname, "rb");
    if (encInfo->secret_fptr== NULL)
    {
        printf("Error: File does not exist\n");
        printf("Read and validate is not successfully done\n");
        return failure; // failure
    }
    
    fclose(encInfo->secret_fptr);

    printf("INFO: Source image file validated\n");
    printf("INFO: Secret file validated\n");

    //validate output file
    if (argv[4] != NULL)
    {
        int len2 = strlen(argv[4]);

        if (len2 < 5 || strcmp(argv[4] + len2 - 4, ".bmp") != 0)
        {
            printf("Error: Output file must be .bmp\n");
            printf("Read and validate is not successfully done\n");
            return failure;
        }

        encInfo->output_image_fname = argv[4];
    }
    else
    {
        encInfo->output_image_fname = "default.bmp";
    }
    encInfo->output_image_fptr = fopen(encInfo->output_image_fname, "wb");
    if (encInfo->output_image_fptr== NULL)
    {
        printf("Error: Cannot create output file\n");
        printf("Read and validate is not successfully done\n");
        return failure; // failure
    }
    
    fclose(encInfo->output_image_fptr);
    return success;

}

Status do_encoding(char *argv[], EncodeInfo *encInfo)
{
    printf("INFO: Starting encoding process\n");

    if((open_files(encInfo))==success)
    {
        if((check_capacity(encInfo))==success)
        {
            copy_bmp_header(encInfo);

            encode_magic_string(MAGIC_STRING ,encInfo);

            encode_secret_file_extn(encInfo);

            encode_secret_file_size(encInfo->secret_file_size, encInfo);

            encode_secret_file_data(encInfo);

            copy_remaining_img_data(encInfo);
            
            fclose(encInfo->src_image_fptr);
            fclose(encInfo->secret_fptr);
            fclose(encInfo->output_image_fptr);

            return success;
        }
    }
    return failure;
}

/* 
 * Get File pointers for i/p and o/p files
 * Inputs: Src Image file, Secret file and
 * Stego Image file
 * Output: FILE pointer for above files
 * Return Value: success or failure, on file errors
 */
Status open_files(EncodeInfo *encInfo)
{
    printf("INFO: Opening required files\n");

    encInfo->src_image_fptr = fopen(encInfo->src_image_fname, "rb");

    if (encInfo->src_image_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->src_image_fname);

    	return failure;
    }
    else
    {
        printf("INFO: Opened %s successfully\n",encInfo->src_image_fname );
    }

    encInfo->secret_fptr = fopen(encInfo->secret_fname, "rb");

    if (encInfo->secret_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->secret_fname);

    	return failure;
    }
    else
    {
        printf("INFO: Opened %s successfully\n",encInfo->secret_fname );
    }

    encInfo->output_image_fptr = fopen(encInfo->output_image_fname, "wb");

    if (encInfo->output_image_fptr == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", encInfo->output_image_fname);

    	return failure;
    }
    else
    {
        printf("INFO: created %s successfully\n",encInfo->output_image_fname );
    }

    return success;
}

Status check_capacity(EncodeInfo *encInfo)
{
    printf("INFO: Checking capacity to encode\n");

    unsigned int image_capacity;
    unsigned long int encoding_things;

    // Get the capacity of the source BMP image
    image_capacity = get_image_size_for_bmp(encInfo->src_image_fptr);

    // Get the size of the secret file
    encInfo->secret_file_size = get_file_size(encInfo->secret_fptr);

    // Calculate total bits required for encoding:
    // Magic string size +
    // 4 bytes for extension size +
    // extension data size +
    // 4 bytes for secret file size +
    // secret file data size
    // Multiply by 8 because 1 byte needs 8 image bytes for LSB encoding

    encoding_things = (strlen(MAGIC_STRING) + 4 + strlen(encInfo->secret_extn) + 4 + encInfo->secret_file_size) * 8;
    
    if(image_capacity > encoding_things)
    {
        printf("INFO: Sufficient capacity available\n");
        printf("DEBUG: Image capacity = %u bytes\n", image_capacity);
        return success;
    }
    else
    {
        printf("ERROR: Insufficient image capacity\n");
        return failure;
    }
    
}

unsigned int get_image_size_for_bmp(FILE *fptr_image)
{
    unsigned int width, height;
    // Seek to 18th byte
    fseek(fptr_image, 18, SEEK_SET);

    // Read the width (an int)
    fread(&width, sizeof(int), 1, fptr_image);
    printf("width = %u\n", width);

    // Read the height (an int)
    fread(&height, sizeof(int), 1, fptr_image);
    printf("height = %u\n", height);

    // Return image capacity
    return width * height * 3;
}

unsigned int get_file_size(FILE *fptr)
{
    // Move to end of file
    fseek(fptr, 0, SEEK_END);

    // Get file size
    unsigned int size = ftell(fptr);

    // Move back to beginning
    rewind(fptr);

    return size;
}


Status copy_bmp_header(EncodeInfo *encInfo)
{
    // file offset to the 0 index
    fseek(encInfo->src_image_fptr, 0, SEEK_SET);

    unsigned char header[54];

    // read 54 bytes from source file
    fread(header,1,54,encInfo->src_image_fptr);

    // write 54 bytes to output file
    fwrite(header,1,54,encInfo->output_image_fptr);

    return success;
}
Status encode_magic_string(const char *magic_string, EncodeInfo *encInfo)
{
    printf("INFO: Encoding magic string\n");

    int len = strlen(magic_string);
    char buffer_8[8];
    for(int i=0;i<len;i++)
    {
        // read 8 bytes from source file
        fread(buffer_8,1,8,encInfo->src_image_fptr);

        encode_1byte_to_lsb(magic_string[i], buffer_8);

        // write 8 bytes to output file
        fwrite(buffer_8,1,8,encInfo->output_image_fptr);
    }
    return success;
}

Status encode_secret_file_extn(EncodeInfo *encInfo)
{
    printf("INFO: Encoding secret file extension size\n");

    //encode extension size
    int len = strlen(encInfo->secret_extn);
    char buffer_32[32];

    //read 32 bytes from source image file
    fread(buffer_32,1,32,encInfo->src_image_fptr);

    encode_4byte_to_lsb(len,buffer_32);

    //write encoded bytes to output image file
    fwrite(buffer_32,1,32,encInfo->output_image_fptr);

    printf("INFO: Encoding secret file extension\n");

    //encode secret extension
    char buffer_8[8];
    for(int i=0;i<len;i++)
    {
        //read 8 bytes from source image file
        fread(buffer_8,1,8,encInfo->src_image_fptr);

        encode_1byte_to_lsb(encInfo->secret_extn[i],buffer_8);

        //write encoded bytes to output image file
        fwrite(buffer_8,1,8,encInfo->output_image_fptr);
    }
    return success;

}

Status encode_secret_file_data(EncodeInfo *encInfo)
{
    printf("INFO: Encoding secret file data\n");

    char secret_ch;
    char buffer_8[8];

    // Move to beginning of secret file
    rewind(encInfo->secret_fptr);

    while(fread(&secret_ch, 1, 1, encInfo->secret_fptr) == 1)
    {
        // Read 8 bytes from source image file
        fread(buffer_8, 1, 8, encInfo->src_image_fptr);

        // Encode secret character
        encode_1byte_to_lsb(secret_ch, buffer_8);

        // Write encoded bytes to output image file
        fwrite(buffer_8, 1, 8, encInfo->output_image_fptr);
    }

    return success;
}

Status encode_secret_file_size(long int file_size, EncodeInfo *encInfo)
{
    printf("INFO: Encoding secret file size\n");

    char buffer_32[32];

    // read 32 bytes from source image file
    fread(buffer_32, 1, 32, encInfo->src_image_fptr);

    // Encode secret file size 
    encode_4byte_to_lsb(file_size, buffer_32);

    // Write encoded bytes to output image file
    fwrite(buffer_32, 1, 32, encInfo->output_image_fptr);

    printf("DEBUG: Secret file size = %ld bytes\n", encInfo->secret_file_size);

    return success;
    
}

Status encode_1byte_to_lsb(char data, char *buffer_8)
{
    for(int i = 0; i < 8; i++)
    {
        // GET bit from data (MSB to LSB)
        int bit = (data >> (7 - i)) & 1;

        // CLEAR LSB bit
        buffer_8[i] = buffer_8[i] & (~1);

        // SET bit into LSB
        buffer_8[i] = buffer_8[i] | bit;
    }

    return success;
}


Status encode_4byte_to_lsb(int data, char *buffer_32)
{
    for(int i = 0; i < 32; i++)
    {
        // Get one bit from integer
        int bit = (data >> (31 - i)) & 1;

        // Clear LSB
        buffer_32[i] = buffer_32[i] & (~1);

        // Store bit in LSB
        buffer_32[i] = buffer_32[i] | bit;
    }

    return success;
}

Status copy_remaining_img_data(EncodeInfo *encInfo)
{
    printf("INFO: Copying remaining image data\n");

    char ch;

    // Copy remaining bytes till EOF
    while(fread(&ch, 1, 1, encInfo->src_image_fptr) == 1)
    {
        fwrite(&ch, 1, 1, encInfo->output_image_fptr);
    }

    return success;
}