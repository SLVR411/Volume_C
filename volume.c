// Modifies the volume of an audio file

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

// Number of bytes in .wav header
const int HEADER_SIZE = 44;

int main(int argc, char *argv[])
{
    // Check command-line arguments
    if (argc != 4)
    {
        printf("Usage: ./volume input.wav output.wav factor\n");
        return 1;
    }

    // Open files and determine scaling factor
    FILE *input = fopen(argv[1], "r");
    if (input == NULL)
    {
        printf("Could not open file.\n");
        return 1;
    }

    FILE *output = fopen(argv[2], "w");
   if (input == NULL) 
    {
        printf("Could not open file.\n");
        return 1;
    }

    float factor = atof(argv[3]);

    // TODO: Copy header from input file to output file
        //create buffer for file  
    uint8_t header[HEADER_SIZE];

       // read first 44 byte from the file
    fread(header, HEADER_SIZE, 1, input);

    //copy to the output
    fwrite(header, HEADER_SIZE, 1, output);

    // TODO: Read samples from input file and write updated data to output file
    //create buffer for single sample
    int16_t buffer;
    
    //read single sample into buffer
    while(fread(&buffer,sizeof(int16_t),1, input))
    {
    //increase volume for sample
    buffer *= factor;

    //write updated to output
    fwrite(&buffer, sizeof(int16_t),1 ,output);        
    }

    // Close files
    fclose(input);
    fclose(output);
}