#include "mp3_header.h"

int view(struct MP3 *mp3)
{
    // Open the MP3 file
    mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");

    if(mp3->org_mp3_fptr == NULL)
    {
        printf("Failed To Open MP3 File\n");
        return 0;
    }

    // Skip the MP3 header (10 bytes)
    fseek(mp3->org_mp3_fptr, 10, SEEK_SET);

    char tag[5];
    unsigned int size;

    // Loop 6 times for the 6 TAGS (TPE1, TALB, TIT2, TYER, TCON, COMM)
    for(int i = 0; i < 6; i++)
    {

        // Read TAG(4 bytes)
        if(fread(tag, 4, 1, mp3->org_mp3_fptr) != 1)
        {
            printf("Error Reading Data\n");
            return 0;
        }

        tag[4] = '\0';

        // Read SIZE (4 bytes)
        if(fread(&size, 4, 1, mp3->org_mp3_fptr) != 1)
        {
            printf("Error Reading Data\n");
            return 0;
        } 
        
        // Convert from Big Endian to Little Endian (SIZE stored in Big Endian format in MP3 file)
        toggle_endianess(&size);

        // Ignoring the First Byte of Frame Content (Print SIZE-1 when printing the frame content)
        size--;

        // Skip 2 bytes of FLAG + 1 byte 
        fseek(mp3->org_mp3_fptr, 3, SEEK_CUR);

        // Print TAG type
        tag_to_name(tag);

        // Print the Frame Content
        print_tag_data(mp3, size);
    
    }

    fclose(mp3->org_mp3_fptr);

    return SUCCESS;

}

void print_tag_data(struct MP3 *mp3, unsigned int size)
{
    // Print the Frame Content
    char buffer[size + 1];

    if(fread(buffer, size, 1, mp3->org_mp3_fptr) != 1)
    {
        printf("Error Reading Data\n");
        return;
    }

    buffer[size] = '\0';

    printf("%s\n", buffer);

}

void tag_to_name(char *tag)
{
    if(strcmp(tag, "TPE1") == 0)
    printf("Artist -> ");

    if(strcmp(tag, "TALB") == 0)
    printf("Album -> ");
    
    if(strcmp(tag, "TIT2") == 0)
    printf("Title -> ");
    
    if(strcmp(tag, "TYER") == 0)
    printf("Year -> ");
    
    if(strcmp(tag, "TCON") == 0)
    printf("Content Type -> ");
    
    if(strcmp(tag, "COMM") == 0)
    printf("Comments -> ");
}
