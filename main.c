/*
  NAME                   : K.NIRMALA JYOTHI
  REG NO                 : 25048_037
  SUBMISSION DATE        : 22-5-26

  ------------------------------------------------------------ENCODING---------------------------------------------------------
1. check_operation()

    Checks the command line option entered by the user.
    Identifies whether the operation is Encoding (-e) or Decoding (-d).
    Returns:
    encode → for encoding operation
    decode → for decoding operation
    unsupported → for invalid option

2. validate_encode_args()

    Validates all command line arguments for encoding.
    Checks whether:
    Source image is a .bmp file
    Secret file is .txt, .c, or .cpp
    Output file is .bmp
    Verifies file existence.
    Extracts and stores secret file extension.
    Assigns default output filename if not provided.
    Returns success if validation passes.

3. do_encoding()

    Main function that controls complete encoding process.
    Performs:
    Opening files
    Capacity checking
    BMP header copying
    Magic string encoding
    Secret file extension encoding
    Secret file size encoding
    Secret data encoding
    Remaining image data copying
    Closes all opened files after completion.

4. open_files()

    Opens:
    Source BMP image
    Secret file
    Output stego image
    Opens files in binary mode.
    Displays error message if any file opening fails.

5. check_capacity()

    Checks whether source image has enough capacity to store secret data.
    Calculates:
    Magic string size
    Extension size
    Secret file size
    Ensures image can hold all encoded data.
    Returns success if capacity is sufficient.

6. get_image_size_for_bmp()

    Reads BMP image width and height.
    Width is stored at offset 18.
    Height is stored after width.
    Calculates image capacity using:width * height * 3
    Returns total image size.
    get_file_size()
    Finds size of secret file.
    Uses:
    fseek()
    ftell()
    rewind()
    Returns file size in bytes.

8. copy_bmp_header()

    Copies first 54 bytes of BMP image.
    Preserves original BMP header in output image.
    Ensures output image remains a valid BMP file.

9. encode_magic_string()

    Encodes predefined magic string into image.
    Used for authentication during decoding.
    Reads 8 bytes from image for each character.
    Stores one character using LSB encoding.

10. encode_secret_file_extn()

    Encodes secret file extension size.
    Encodes extension characters like:
    .txt
    .c
    .cpp
    Helps decoder recreate original file extension.

11. encode_secret_file_size()

    Encodes size of secret file into image.
    Uses 32 bytes of image data.
    Stores file size using LSB encoding.

12. encode_secret_file_data()

    Encodes actual secret file content.
    Reads secret file character by character.
    Stores each character inside image bytes using LSB technique.

13. encode_1byte_to_lsb()

    Encodes 1 byte of data into 8 image bytes.
    Steps:
    Extract one bit from data
    Clear image byte LSB
    Store bit in LSB
    Performs bitwise operations for encoding.

14. encode_4byte_to_lsb()

    Encodes 4-byte integer into 32 image bytes.
    Used for:
    File size
    Extension size
    Stores each bit into image byte LSB.

15. copy_remaining_img_data()

    Copies remaining image data after encoding completes.
    Preserves rest of image unchanged.
    Ensures final stego image looks identical to original image.

    -----------------------------------------------------------DECODING--------------------------------------------------------

1.validate_decode_args()

    Validates command line arguments for decoding.
    Checks whether input file is a .bmp file.
    Verifies if the file exists.
    Stores encoded image filename.
    Removes extension from default output filename if present.
    Returns success if validation passes.

2. do_decoding()

    Main function controlling complete decoding process.
    Performs:
    Opening encoded image file
    Decoding magic string
    Decoding secret file extension
    Decoding secret file size
    Decoding secret file data
    Closes all opened files after decoding.

3. open_img_files()

    Opens encoded BMP image in read binary mode (rb).
    Checks whether file opened successfully.
    Displays error if file opening fails.

4. decode_magic_string()

    Decodes predefined magic string from encoded image.
    Moves file pointer to 54th byte (after BMP header).
    Reads 8 image bytes for each character.
    Uses LSB decoding to retrieve original characters.
    Compares decoded string with original magic string.
    Returns failure if strings do not match.

5. decode_secret_file_extn()

    Decodes secret file extension size.
    Reads 32 bytes from image to retrieve extension size.
    Decodes actual extension characters like:
    .txt
    .c
    .cpp
    Creates output filename:decoded.txt
    Opens decoded output file in write binary mode.

6. decode_secret_file_size()

    Decodes size of hidden secret file.
    Reads 32 bytes from encoded image.
    Uses LSB decoding to retrieve original file size.
    Stores decoded size in structure.

7. decode_secret_file_data()

    Decodes actual hidden file content.
    Reads 8 bytes from image for each character.
    Retrieves original data using LSB decoding.
    Writes decoded data into output file.

8. decode_1byte_to_lsb()

    Decodes 1 byte of data from 8 image bytes.
    Steps:
    Extract LSB from each image byte
    Left shift data
    Store extracted bit
    Reconstructs original character.

9. decode_4byte_to_lsb()

    Decodes 4-byte integer from 32 image bytes.
    Used for:
    Extension size
    Secret file size
    Extracts one bit from each image byte using LSB.

*/

#include <stdio.h>
#include<string.h>
#include "encode.h"
#include "decode.h"
#include"common.h"

int main(int argc, char *argv[])
{
    EncodeInfo encodeInfo;
    DecodeInfo decodeInfo;
    if( argc == 1 )
    {
        printf("ERROR : Invalid operation\n");
	// print -> Error + usage msg
	    printf("Usage for Encoding : ./a.out -e <beautiful.bmp> <secret.txt> [output.bmp]\n");
        printf("Usage for Decoding : ./a.out -d <output.bmp> [output_file]\n");
        return failure;
    }
    // ----------------------------------encoding-------------------------------------
    int opr = check_operation(argv[1]);

    if( opr == encode )
    {
        if( argc < 4 || argc > 5 )
        {
            printf("ERROR : Invalid arguments for encode\n");
            printf("Usage for Encoding : ./a.out -e <beautiful.bmp> <secret.txt> [output.bmp]\n");
            // print -> Error + usage msg
            return failure;
        }
        
        if(validate_encode_args(argv, &encodeInfo) == failure)
        {
            printf("Encode validation failed\n");
            return failure;
        }
        printf("Validation successful\n");

        if(do_encoding(argv, &encodeInfo) == success)
        {
            printf("Encoding completed successfully\n");

            printf("Source file  : %s\n", encodeInfo.src_image_fname);
            printf("Secret file  : %s\n", encodeInfo.secret_fname);
            printf("Output file  : %s\n", encodeInfo.output_image_fname);
        }
        else
        {
            printf("Encoding failed\n");
            return failure;
        }
    }
    //----------------------------------------decoding---------------------------------------
    else if( opr == decode )
    {
        if( argc < 3 || argc > 4 )	
        {
            printf("ERROR : Invalid arguments for decode\n");
            printf("Usage for Decoding : ./a.out -d <output.bmp> [output_file]\n");
            // print -> Error + usage msg
            return failure;
        }
        if(validate_decode_args(argv, &decodeInfo) == failure)
        {
            printf("Decode validation failed\n");
            return failure;
        }

        printf("Validation successful\n");

        if(do_decoding(argv, &decodeInfo) == success)
        {
            printf("Decoding completed successfully\n");
        }
        else
        {
            printf("Decoding failed\n");
            return failure;
        }
    }
    //-------------------------------------------invalid option---------------------------------
    else
    {
        printf("ERROR : Unsupported operation\n");
        return failure;
    }
    return success;
}
