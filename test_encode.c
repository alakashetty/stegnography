#include <stdio.h>
#include <string.h>
#include "encode.h"
#include "types.h"
#include "decode.h"

OperationType check_operation_type(char *argv[]);

int main(int argc,char **argv)
{
    if(check_operation_type(argv)== e_encode)
    {
        printf("Selected Encoding\n");
        EncodeInfo encoding;
        if(read_and_validate_encode_args(argv, &encoding)==e_success)
        {
            printf("Read and validated encode arg is a success\n");
            printf("-----strated encoding-----\n");
            if(do_encoding(&encoding)==e_success)
            {
                printf("Encoding is successfully done\n");
                
            else
            {
                printf("Encoding is a failure\n");
                return 1;
            }
            }
        else
        {
            printf("Read and validated encode arg is a failure\n");
            return 1;
        }
    }
    else if(check_operation_type(argv)== e_decode)
    {
        printf("Selected Decoding\n");
        DecodeInfo decoding;
        if(read_and_validate_decode_args(argv, &decoding)==e_success)
        {
            printf("Read and validated decode arg is a success\n");
            if(do_decoding(&decoding)==e_success)
            {
                printf("Decoding is successfully done\n");
            }
            else
            {
                printf("Decoding is a failure\n");
                return 1;
            }
        }
        else
        {
            printf("Read and validated decode arg is a failure\n");
            return 1;
        }
    }
    else
    {
        printf("Invalid arguements\nFor encoding : ./a.out -e beautiful.bmp secret.txt [stego.bmp]\nFor decoding : ./a.out -d stego.bmp [output.txt]\n");
    }
    return 0;
}

OperationType check_operation_type(char *argv[])
{
    if(strcmp(argv[1], "-e") == 0)
    {
        return e_encode;
    }
    else if(strcmp(argv[1], "-d") == 0)
    {
        return e_decode;
    }
    else
    {
        return e_unsupported;
    }
}