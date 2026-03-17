#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "encode.h"
#include "types.h"
#include "common.h"

/*---------------------------Bmp file size extraction---------------------------*/
uint get_image_size_for_bmp(FILE *fptr_image)
{
    uint width, height;
    fseek(fptr_image, 18, SEEK_SET);
    fread(&width, sizeof(uint), 1, fptr_image);
    fread(&height, sizeof(uint), 1, fptr_image);
    return width * height * 3;
}

/*------------------------------- Open files ----------------------------------*/
Status open_files(EncodeInfo *encInfo)
{
    encInfo->fptr_src_image = fopen(encInfo->src_image_fname, "rb");

    if (!encInfo->fptr_src_image){
        fprintf(stderr, "ERROR: Unable to open source image file\n");
        return e_failure;
    }

    encInfo->fptr_secret = fopen(encInfo->secret_fname, "rb");

    if (!encInfo->fptr_secret){
        fprintf(stderr, "ERROR: Unable to open secret file\n");
        return e_failure;
    }

    encInfo->fptr_stego_image = fopen(encInfo->stego_image_fname, "wb");

    if (!encInfo->fptr_stego_image){
        fprintf(stderr, "ERROR: Unable to open stego image file\n");
        return e_failure;
    }

    return e_success;
}

/*----------------------- Read and validate arguments --------------------------*/
Status read_and_validate_encode_args(char *argv[], EncodeInfo *encInfo)
{
    if (!argv[2] || !argv[3])
    {
        fprintf(stderr, "ERROR: Invalid arguments\n");
        return e_failure;
    }

    if (strstr(argv[2], ".bmp") == NULL)
    {
        fprintf(stderr, "ERROR: Source image must be .bmp\n");
        return e_failure;
    }
    encInfo->src_image_fname = argv[2];

    if (strstr(argv[3], ".") == NULL)
    {
        fprintf(stderr, "ERROR: Secret file must have an extension\n");
        return e_failure;
    }
    encInfo->secret_fname = argv[3];
    strcpy(encInfo->extn_secret_file, strstr(argv[3], "."));

    if (argv[4])
    {
        if (strstr(argv[4], ".bmp") == NULL)
        {
            fprintf(stderr, "ERROR: Output file must be .bmp\n");
            return e_failure;
        }
        encInfo->stego_image_fname = argv[4];
    }
    else
    {
        encInfo->stego_image_fname = "stego.bmp";
    }

    return e_success;
}

/*---------------------------- do_encoding ------------------------------------*/
Status do_encoding(EncodeInfo *encInfo){
    strcpy(encInfo->magic_string, MAGIC_STRING);

    if (open_files(encInfo) != e_success)
        return e_failure;

    if (check_capacity(encInfo) != e_success)
    {
        fprintf(stderr, "ERROR: Insufficient image capacity for encoding\n");
        return e_failure;
    }

    if (copy_bmp_header(encInfo) != e_success)
    {
        fprintf(stderr, "ERROR: Failed to copy BMP header\n");
        return e_failure;
    }

    if (encode_magic_string(encInfo->magic_string,
                             strlen(encInfo->magic_string),
                             encInfo) != e_success)
    {
        fprintf(stderr, "ERROR: Failed to encode magic string\n");
        return e_failure;
    }

    if (encode_extn_size(strlen(encInfo->extn_secret_file), encInfo) != e_success)
    {
        fprintf(stderr, "Oops...Failed to encode extension size...!\n");
        return e_failure;
    }

    if (encode_secret_file_extn(encInfo->extn_secret_file, encInfo) != e_success)
    {
        fprintf(stderr, "ERROR: Failed to encode secret file extension\n");
        return e_failure;
    }

    if (encode_secret_file_size(encInfo->size_secret_file, encInfo) != e_success)
    {
        fprintf(stderr, "ERROR: Failed to encode secret file size\n");
        return e_failure;
    }

    if (encode_secret_file_data(encInfo) != e_success)
    {
        fprintf(stderr, "ERROR: Failed to encode secret file data\n");
        return e_failure;
    }

    if (copy_remaining_img_data(encInfo->fptr_src_image,
                                encInfo->fptr_stego_image) != e_success)
    {
        fprintf(stderr, "ERROR: Failed to copy remaining image data\n");
        return e_failure;
    }

    return e_success;
}

/*------------------------- Encode extension size -----------------------------*/
Status encode_extn_size(int size, EncodeInfo *encInfo)
{
    if (encode_size_to_lsb(size, encInfo) != e_success)
        return e_failure;
    return e_success;
}

/*------------------------------ Check capacity -------------------------------*/
Status check_capacity(EncodeInfo *encInfo)
{
    encInfo->image_capacity = get_image_size_for_bmp(encInfo->fptr_src_image);
    encInfo->size_secret_file = get_file_size(encInfo->fptr_secret);

    long required_size =
        (strlen(encInfo->magic_string) * 8) +
        32 +
        (strlen(encInfo->extn_secret_file) * 8) +
        32 +
        (encInfo->size_secret_file * 8);

    return (encInfo->image_capacity >= required_size) ?
            e_success : e_failure;
}

/*------------------------------- Get file size -------------------------------*/
uint get_file_size(FILE *fptr)
{
    fseek(fptr, 0, SEEK_END);
    uint size = ftell(fptr);
    rewind(fptr);
    return size;
}

/*------------------------------ Copy BMP header ------------------------------*/
Status copy_bmp_header(EncodeInfo *encInfo)
{
    char buffer[54];
    rewind(encInfo->fptr_src_image);
    fread(buffer, 54, 1, encInfo->fptr_src_image);
    fwrite(buffer, 54, 1, encInfo->fptr_stego_image);
    return e_success;
}

/*---------------------------- Encode magic string ----------------------------*/
Status encode_magic_string(char *data, int size, EncodeInfo *encInfo)
{
    return encode_data_to_image(data, size, encInfo);
}

/*---------------------------- Encode data to image ---------------------------*/
Status encode_data_to_image(char *data, int size, EncodeInfo *encInfo)
{
    for (int i = 0; i < size; i++)
    {
        fread(encInfo->image_data, 8, 1, encInfo->fptr_src_image);
        encode_byte_to_lsb(data[i], encInfo->image_data);
        fwrite(encInfo->image_data, 8, 1, encInfo->fptr_stego_image);
    }
    return e_success;
}

/*---------------------------- Encode byte to LSB -----------------------------*/
Status encode_byte_to_lsb(char data, char *image_buffer)
{
    for (int i = 0; i < 8; i++)
    {
        int bit = (data >> (7 - i)) & 1;
        image_buffer[i] = (image_buffer[i] & 0xFE) | bit;
    }
    return e_success;
}

/*----------------------------- Encode size to LSB ----------------------------*/
Status encode_size_to_lsb(int size, EncodeInfo *encInfo)
{
    char buffer[32];
    fread(buffer, 32, 1, encInfo->fptr_src_image);

    for (int i = 0; i < 32; i++)
    {
        int bit = (size >> (31 - i)) & 1;
        buffer[i] = (buffer[i] & 0xFE) | bit;
    }

    fwrite(buffer, 32, 1, encInfo->fptr_stego_image);
    return e_success;
}

/*------------------------- Encode secret file extension ----------------------*/
Status encode_secret_file_extn(char *file_extn, EncodeInfo *encInfo)
{
    return encode_data_to_image(file_extn, strlen(file_extn), encInfo);
}

/*------------------------- Encode secret file size ---------------------------*/
Status encode_secret_file_size(long file_size, EncodeInfo *encInfo)
{
    return encode_size_to_lsb(file_size, encInfo);
}

/*------------------------- Encode secret file data ---------------------------*/
Status encode_secret_file_data(EncodeInfo *encInfo)
{
    char *buffer = malloc(encInfo->size_secret_file);
    if (!buffer)
        return e_failure;

    rewind(encInfo->fptr_secret);
    fread(buffer, encInfo->size_secret_file, 1, encInfo->fptr_secret);
    encode_data_to_image(buffer, encInfo->size_secret_file, encInfo);
    free(buffer);
    return e_success;
}

/*------------------------ Copy remaining image data --------------------------*/
Status copy_remaining_img_data(FILE *fptr_src, FILE *fptr_dest)
{
    char ch;
    while (fread(&ch, 1, 1, fptr_src) == 1)
        fwrite(&ch, 1, 1, fptr_dest);

    return e_success;
}

/*----------------------------------- EOF ------------------------------------*/
