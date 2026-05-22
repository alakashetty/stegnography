#ifndef DECODE_H
#define DECODE_H
#include <stdio.h>
#include "types.h"
#include "common.h"
typedef struct _DecodeInfo
{
    char *stego_image_fname;
    FILE *fptr_stego_image;
    char extn_secret_file[10];
    char *output_fname;
    FILE *fptr_output;
    int size_secret_file;
    char image_data[8];
} DecodeInfo;
Status read_and_validate_decode_args(char **argv, DecodeInfo *decInfo);
Status do_decoding(DecodeInfo *decInfo);
Status open_decode_files(DecodeInfo *decInfo);
Status decode_magic_string(DecodeInfo *decInfo);
Status decode_data_from_image(int size,FILE *fptr, char *data);
char decode_byte_from_lsb(char *image_buffer);
Status decode_extn_size(DecodeInfo *decInfo);
int decode_int_from_lsb(FILE *fptr);
Status decode_secret_file_extn(int size,DecodeInfo *decInfo);
Status decode_secret_file_size(DecodeInfo *decInfo);
Status decode_secret_file_data(DecodeInfo *decInfo);

#endif
