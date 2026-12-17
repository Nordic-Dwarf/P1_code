/*
*Kasper Pol Engell-Nørregård
*created:
*4/12 2026
*last edited: 
*8/12 2026
*/

#include <stdio.h>

void secret_decryption(int size_txt, FILE *pf1, FILE *pf2);

void main(int argc, char* argv[]) 
{

    FILE* pic_in;
    FILE* txt_out;
    int tmp_copy;
    int txt_lngth;

    printf("indtast længden på din tekst ");
    scanf("%d",&txt_lngth);

    if (argc >= 2) //hent det indkodede billede
    {
        pic_in = fopen(argv[1], "r");
    }
    else
    {
        printf("image file not found");
    }

    if (argc >= 3) //hent en tekstfil at skrive den hemmelige besked i, eller skriv det i terminalen hvis en fil ikke er givet
    {
        txt_out = fopen(argv[2], "wb");
    }
    else
    {
        printf("text output not found sending result to terminal\n");
        txt_out = stdout;
    }


    fseek(pic_in, 0x70, SEEK_SET); // ryk til slutningen af headeren
    secret_decryption(txt_lngth, pic_in, txt_out); //decrypter billedet
    putc(tmp_copy, txt_out); // udskriv resultatet

    fclose(pic_in);
    fclose(txt_out);

    return;
}

void secret_decryption(int size_txt, FILE *input, FILE *filoutput)
{
	int buffer=0, 
        i, 
        j = 0;
	int ch,
        bit_msg;
	for (i = 0; i < (size_txt * 8); i++)
	{
		j++;
		ch = fgetc(input); //hent en byte fra billedet
		bit_msg = (ch & 1); //lav en kopi af byten fra billedet
		if (bit_msg) //set den næste bit i buffer til samme værdi som sidste bit i bit_msg
        {
			buffer = (buffer << 1) | 1;
		}
		else
		{
			buffer = buffer << 1;
		}

		if ( j == 8)//udskriv tegnet når byten er fyldt
		{
			putc(buffer, filoutput);
			j=0;
			buffer = 0;
		}
	}
}

