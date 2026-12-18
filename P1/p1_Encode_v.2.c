/*
*Kasper Pol Engell-Nørregård
*created:
*18/11 2026
*last edited: 
*5/12 2026
*/

#include <stdio.h>

int get_bit(char byte, int bit);
int size_of_image(FILE* pic_in);

void main(int argc, char* argv[]) {
    FILE* txt_in;
    FILE* pic_in;
    FILE* pic_out;
    int storage;
    int txt_lngth;

    //hent tekstfilen
    if (argc >= 2)
        txt_in = fopen(argv[1], "r");
    else
        printf("no input text file please try again\n");

    //hent inputbilledet
    if (argc >= 3)
        pic_in = fopen(argv[2], "r");
    else
        printf("no input picture please try again\n");

    //hent output position
    if (argc >= 4)
        pic_out = fopen(argv[3], "wb");
    else
        pic_out = stdout;

    storage = size_of_image(pic_in);

    fseek(txt_in, 0L, SEEK_END);
    txt_lngth = ftell(txt_in);
    fseek(txt_in, 0L, SEEK_SET);

    printf("chosen file is %d symbols\n",txt_lngth);
    if (txt_lngth > storage)
        printf("text is too long please shorten text or choose a larger image\n");


    char buffer_img = 0,
         buffer_txt = 0,
         tmp_cpy;
    int i,
        bit_msg,
        file_byte_lsb;

    while(ftell(pic_in) < 0x70) //kopier headeren med informationen om billedet så det fortsætter med at kunnne læses som et billede
	{
		tmp_cpy = fgetc(pic_in);
		fputc(tmp_cpy,pic_out);

	}
    fseek(pic_in, 0x70, SEEK_SET); //flyt til slutningen af headeren
    fseek(txt_in,0L,SEEK_SET); // flyt til starten af teskt dokumentet

    while ((buffer_txt = fgetc(txt_in)) != EOF) //hent den næste byte i teksten indtil du får EOF som er sluttegnet
    {
        for(i = 1; i <= 8; i++)
		{
			buffer_img = fgetc(pic_in); //hent den næste byte af billedet

			file_byte_lsb = (buffer_img & 1); //lav en kopi af buffer_img?

			bit_msg = get_bit(buffer_txt, i); //hent den 8-i-ene bit fra bogstavet

			if(file_byte_lsb == bit_msg)
			{
				fputc(buffer_img, pic_out); // hvis bitten allerede passer så gem byten fra billedet som den er
			}
			else
			{
				if(file_byte_lsb == 0)
                {
					buffer_img = (buffer_img | 1); // hvis billedets bit er 0 lav den til 1
                }
                else
                {
					buffer_img = (buffer_img ^ 1); // hvis billedets bit er 1 lav den til 0
                }

				fputc(buffer_img, pic_out);
			}
		}
        
    }

    	while(!feof(pic_in)) //kopier resten af billedet in i vores output billede
	{
		char tmp_cpy = fgetc(pic_in);
		fputc(tmp_cpy,pic_out);

	}

	if(buffer_txt == EOF) //tjek om vi nåede til slutningen af tekstfilen
		printf("\n*** Secret Message Encrypted Successfully ***\n");
	else
		printf("\n*** Failed Encrypting ***\n");
    
    fclose(pic_in);	
	fclose(txt_in);
	fclose(pic_out);

    return;
}

int get_bit(char byte, int bit)
{
	return ((byte >> 8 - bit) & 1); //find den rigtige bit i buffer.txt
}

int size_of_image(FILE* pic_in)
{
	int width, height, smblspace;

	fseek(pic_in, 0x12, SEEK_SET); //placer søgeren ved højde og bredde information (det står i billedefilen når den bliver åbnet som tekst)
	fread(&width, sizeof(int), 1, pic_in); //aflæs billedets bredde og skriv resultatet i width
	fread(&height, sizeof(int), 1, pic_in); //aflæs billedets højte og skriv resultatet i height
    smblspace=(width * height * 3) / 8; //lav en int for antal symboler der kan indskrives i lsb i billedet
	printf("Dimensions of the Image is %d x %d for a total symbol storage space of %d\n", width, height, smblspace); //udskriv højte, bredde og total plads i billedet
	fseek(pic_in, 0L, SEEK_SET); //ryk tilbage til starten af dokumentet


	return (smblspace);
}