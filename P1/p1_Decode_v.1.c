/*
*Kasper Pol Engell-Nørregård
*created:
*4/12 2026
*last edited: 
*5/12 2026
*/

#include <stdio.h>

void secret_decryption(int size_txt, FILE *pf1, FILE *pf2);

void main(int argc, char* argv[]) 
{

    FILE* pic_in;
    FILE* txt_out;
    int tmp_copy;
    int txt_lngth;
    txt_lngth = 86;

    if (argc >= 2) 
    {
        pic_in = fopen(argv[1], "r");
    }
    else
    {
        printf("image file not found");
    }

    if (argc >= 3) 
    {
        txt_out = fopen(argv[2], "wb");
    }
    else
    {
        printf("text output not found sending result to terminal\n");
        txt_out = stdout;
    }
    secret_decryption(txt_lngth, pic_in, txt_out);
    putc(tmp_copy, txt_out);

    fclose(pic_in);
    fclose(txt_out);

    return;
}

void secret_decryption(int size_txt, FILE *pf1, FILE *pf2)
{
	int file_buff=0, i, j = 0, k = 0;
	int ch,bit_msg;
	char output[250] = {0};
	for (i = 0; i < (size_txt * 8); i++)
	{
		j++;
		ch = fgetc(pf1);
		bit_msg = (ch & 1);
		if (bit_msg)
		{
			file_buff = (file_buff << 1) | 1;
		}
		else
		{
			file_buff = file_buff << 1;
		}

		if ( j == 8)
		{
			putc(file_buff, pf2);
			output[k++] = file_buff;
			j=0;
			file_buff = 0;
		}
	}
	printf("\n*** Secret Text Is ==> %s\n\n", output);
}

