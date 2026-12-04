#include "stb_image.h"
#include <math.h>
#include <string.h>

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include<stdio.h>
#include<time.h>
#include<stdint.h>

void make_mcmeta(char *image_filename){
	strcat(image_filename, ".mcmeta");
	FILE *mcmeta_file = fopen(image_filename, "w");
	if(!mcmeta_file)
		return;

	fprintf(mcmeta_file, "{\n\t\"animation\": {\n\t\t\"frametime\": 1\n\t}\n}");
	fclose(mcmeta_file);
}

void tint_image(char *input_filename, char *output_filename, uint32_t color){

   int w, h, channels;
   uint8_t *base_image = stbi_load(input_filename, &w, &h, &channels, 4);
   if(!base_image){
   	printf("Could not open %s", input_filename);
    	return;
   }

   float r_tint = ((color >> 24) & 0xff)/255.0f;
   float g_tint = ((color >> 16) & 0xff)/255.0f;
   float b_tint = ((color >> 8)  & 0xff)/255.0f;
   float a_tint = (color & 0xff)/255.0f;

   for(int i = 0; i < w*h*4; i += 4){
      base_image[i]   *= r_tint;
      base_image[i+1] *= g_tint;
      base_image[i+2] *= b_tint;
      base_image[i+3] *= a_tint;
   }

   stbi_write_png(output_filename, w, h, 4, base_image, w * 4);
   stbi_image_free(base_image);
}


int main(int argc, char **argv){
   if(argc < 2){
      printf("Error: no argument provided\n");
      printf("Usage: fluidgen <config.txt> [modid]\n");
      return 0;
   }

   FILE *config = fopen(argv[1], "r");
   if(!config){
	  	perror("Error: could not open config file");
	  	return -1;
   }

   FILE *atlas = NULL;
   if(argc > 2){
	  	atlas = fopen("blocks.json", "w");

		if(!atlas){
	  		perror("Error: could not create atlases file");
		  	return -1;
		}
		fprintf(atlas,
			"{\n"
			"\t\"sources\":["
		);
   }

    char buffer[2048];

    char input[512];
    char output[512];
    uint32_t color;

   while(fgets(buffer, 2048, config)){
      sscanf(buffer, "%s %s %x", input, output, &color);

      char input_buf[512];
      char output_buf[512];

      strcpy(input_buf, input);
      strcat(input_buf, "_still.png");
      strcpy(output_buf, output);
      strcat(output_buf, "_still.png");

      tint_image(input_buf, output_buf, color);
      make_mcmeta(output_buf);

      strcpy(input_buf, input);
      strcat(input_buf, "_flow.png");
      strcpy(output_buf, output);
      strcat(output_buf, "_flow.png");

      tint_image(input_buf, output_buf, color);
      make_mcmeta(output_buf);


      char *last_slash = strrchr(output, '/');
      char *out_name = last_slash? last_slash+1 : output;

      if(!atlas)
       	continue;

     	fprintf(atlas,
 	    "\n\t\t{\n"
         "\t\t\t\"type\": \"single\",\n"
         "\t\t\t\"resource\": \"%s:fluid/%s\"\n"
         "\t\t},",
         argv[2], out_name
      );
   }


    fclose(config);
    if(atlas){
   	fseek(atlas, -1, SEEK_CUR);
    	fprintf(atlas, "\n\t]\n}");
   	fclose(atlas );
    }
}
