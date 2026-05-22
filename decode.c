#include<stdio.h>
#include<string.h>
#include "decode.h"
#include "types.h"
#include "common.h"
Status read_and_validate_decode_args(char **argv, DecodeInfo *decInfo)
{    if(strcmp(strchr(argv[2],'.'),".bmp")==0)
    {        decInfo-> stego_image_fname = argv[2];
    }
    else
    {        return e_failure;
    }
    if(argv[3] != NULL)
    {        decInfo-> output_fname = argv[3];
    }
    else    {        decInfo-> output_fname = "output.txt";
    }   return e_success;   
}
Status open_decode_files(DecodeInfo *decInfo)
{
    decInfo->fptr_stego_image = fopen(decInfo->stego_image_fname, "r");
    if (decInfo->fptr_stego_image == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->stego_image_fname);

    	return e_failure;
    }

    decInfo->fptr_output = fopen(decInfo->output_fname, "w");
    if (decInfo->fptr_output == NULL)
    {
    	perror("fopen");
    	fprintf(stderr, "ERROR: Unable to open file %s\n", decInfo->output_fname);

    	return e_failure;
    }
    return e_success;
}
char decode_byte_from_lsb(char *image_buffer)
{    char data = 0;
    for(int i=0;i<8;i++)
    {        data = (data << 1) | (image_buffer[i] & 1);
    }
    return data;
}
Status decode_data_from_image(int size,FILE *fptr, char *data)
{    char image_buffer[8];
    for(int i=0;i<size;i++)
    {        fread(image_buffer,8,1,fptr);
        data[i] = decode_byte_from_lsb(image_buffer);
    }
    return e_success;
}
Status decode_magic_string(DecodeInfo *decInfo)
{
    char magic_string[3];
    decode_data_from_image(2,decInfo->fptr_stego_image,magic_string);
    magic_string[2]='\0';
    if(strcmp(magic_string,MAGIC_STRING)==0)
    {
        return e_success;
    }
    else
    {
        return e_failure;
    }
}
int decode_int_from_lsb(FILE *fptr)
{    
    char image_buffer[32];
    fread(image_buffer,32,1,fptr);
    int data = 0;
    for(int i=0;i<32;i++)
    {        data = (data << 1) | (image_buffer[i] & 1);
    }
    return data;
}
Status decode_extn_size(DecodeInfo *decInfo)
{
    decInfo->size_secret_file = decode_int_from_lsb(decInfo->fptr_stego_image);
    return e_success;
}
Status decode_secret_file_extn(int size,DecodeInfo *decInfo)
{
    decode_data_from_image(size,decInfo->fptr_stego_image,decInfo->extn_secret_file);
    decInfo->extn_secret_file[size]='\0';
    return e_success;   
}
Status decode_secret_file_size(DecodeInfo *decInfo)
{    decInfo->size_secret_file = decode_int_from_lsb(decInfo->fptr_stego_image);
    return e_success;
}
Status decode_secret_file_data(DecodeInfo *decInfo)
{
    char data;
    char image_buffer[8];
    for(int i=0;i<decInfo->size_secret_file;i++)
    {        fread(image_buffer,8,1,decInfo->fptr_stego_image);
        data = decode_byte_from_lsb(image_buffer);
        fwrite(&data,1,1,decInfo->fptr_output);
}
return e_success;
}
Status do_decoding(DecodeInfo *decInfo)
{
    if(open_decode_files(decInfo)== e_success)
    {
        printf("Opened the files successfully\n");
        fseek(decInfo->fptr_stego_image,54,SEEK_SET);
        if(decode_magic_string(decInfo)== e_success)
        {
            printf("Decoded magic string successfully\n");
            if(decode_extn_size(decInfo)== e_success)
            {
                printf("Decoded extn size successfully\n");
                int extn_size = decInfo->size_secret_file;
                if(decode_secret_file_extn(extn_size, decInfo)== e_success)
                {
                    printf("Extension decoded: %s\n", decInfo->extn_secret_file);
                    if(decode_secret_file_size(decInfo)== e_success)
                    {
                        printf("Secret file size decoded: %d\n", decInfo->size_secret_file);
                        if(decode_secret_file_data(decInfo) == e_success)
                        {
                            printf("Secret file data decoded successfully\n");
                            return e_success;
                        }
                        else
                        {
                            printf("Failed to decode secret file data\n");
                            return e_failure;
                        }
                    }
                    else
                    {
                        printf("Failed to decode secret file size\n");
                        return e_failure;
                    }
                }
                else
                {
                    printf("Failed to decode extension\n");
                    return e_failure;
                }
            }
            else
            {
                printf("Failed to decode extension size\n");
                return e_failure;
            }
        }
        else
        {
            printf("Magic string mismatch\n");
            return e_failure;
        }
    }
    else
    {
        printf("Failed to open files\n");
        return e_failure;
    }
    return e_success;
}