#include "mp3_header.h"

int edit(struct MP3 *mp3, char *argv[])
{

    // Open the MP3 file
    mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");

    if(mp3->org_mp3_fptr == NULL)
    {
        printf("Failed To Open MP3 File\n");
        return 0;
    }

    // Open a Temporary MP3 File
    mp3->dup_mp3_fptr = fopen("temp.mp3", "wb");

    if(mp3->dup_mp3_fptr == NULL)
    {
        printf("Failed To Open MP3 File\n");
        return 0;
    }

    // Read the header (10 bytes) and write in temp.mp3
    char buff[10];

    if(fread(buff, 10, 1, mp3->org_mp3_fptr) != 1)
    {
        printf("Error Reading Data\n");
        return 0;
    }

    fwrite(buff, 10, 1, mp3->dup_mp3_fptr);

    unsigned int size;
    char tag[5];

    // Convert to FRAME ID TAG
    char *target_tag;

    if(strcmp(argv[2], "-t") == 0)
        target_tag = "TIT2";
    else if(strcmp(argv[2], "-a") == 0)
        target_tag = "TPE1";
    else if(strcmp(argv[2], "-A") == 0)
        target_tag = "TALB";
    else if(strcmp(argv[2], "-y") == 0)
        target_tag = "TYER";
    else if(strcmp(argv[2], "-m") == 0)
        target_tag = "TCON";
    else if(strcmp(argv[2], "-c") == 0)
        target_tag = "COMM";

    for(int i = 0; i < 6; i++)
    {
        // Read TAG (4 bytes)
        if(fread(tag, 4, 1, mp3->org_mp3_fptr) != 1)
        {
            printf("Error Reading Data\n");
            return 0;
        }

        tag[4] = '\0';

        // Write the TAG into temp.mp3
        fwrite(tag, 4, 1, mp3->dup_mp3_fptr);        

        // Check if the TAG Matches
        // If it does then update with the new frame content for that TAG along with new size
        if(strcmp(tag, target_tag) == 0)
        {
            // Find length of new frame content
            int len = strlen(argv[3]);

            // Convert the length from Little Endian to Big Endian to store in mp3 file
            unsigned int new_size = len + 1; // len + 1 to account for the extra byte before the frame content
            toggle_endianess(&new_size);

            // Write new size (4 bytes) into temp.mp3
            fwrite(&new_size, 4, 1, mp3->dup_mp3_fptr);

            // Read 4 bytes of size of original mp3 file and convert endianness
            if(fread(&size, 4, 1, mp3->org_mp3_fptr) != 1)
            {
                printf("Error Reading Data\n");
                return 0;
            }  
            
            toggle_endianess(&size);

            // Read and write FLAG bytes into temp.mp3
            char buff[3];

            if(fread(buff, 3, 1, mp3->org_mp3_fptr) != 1)
            {
                printf("Error Reading Data\n");
                return 0;
            }
            
            fwrite(buff, 3, 1, mp3->dup_mp3_fptr);  
            
            // Write the new frame content into temp.mp3
            fwrite(argv[3], len, 1, mp3->dup_mp3_fptr);

            // Skip the frame content of the original mp3 file
            fseek(mp3->org_mp3_fptr, size-1, SEEK_CUR);
            
            // Copy remaining data from original file to temp.mp3 until End of File is reached
            char charbuff;
            
            while(fread(&charbuff, 1, 1, mp3->org_mp3_fptr) == 1)
            {
                fwrite(&charbuff, 1, 1, mp3->dup_mp3_fptr);
            }

            // Close both files before renaming
            fclose(mp3->org_mp3_fptr);
            fclose(mp3->dup_mp3_fptr);

            // Rename temp.mp3 to the original filename
            if(rename("temp.mp3", mp3->mp3_filename) != 0)
            {
                printf("Failed to rename temp file\n");
                remove("temp.mp3");
                return 0;
            }

            printf("MP3 file updated successfully\n");

            return SUCCESS;
        }

        // Read and write the original data into temp.mp3
        else
        {
            // Read SIZE
            if(fread(&size, 4, 1, mp3->org_mp3_fptr) != 1)
            {
                printf("Error Reading Data\n");
                return 0;
            }            

            fwrite(&size, 4, 1, mp3->dup_mp3_fptr);

            // Read and write 3 bytes (FLAG 2 bytes + 1 )
            char buff[3];

            if(fread(buff, 3, 1, mp3->org_mp3_fptr) != 1)
            {
                printf("Error Reading Data\n");
                return 0;
            }
            
            fwrite(buff, 3, 1, mp3->dup_mp3_fptr);

            // Convert SIZE from Big Endian to Little Endian
            toggle_endianess(&size);

            // Read and write the frame content into temp.mp3
            char buffer[size];

            if(fread(buffer, size - 1, 1, mp3->org_mp3_fptr) != 1)
            {
                printf("Error Reading Data\n");
                return 0;
            }

            fwrite(buffer, size - 1, 1, mp3->dup_mp3_fptr);

        }

    }

    fclose(mp3->org_mp3_fptr);
    fclose(mp3->dup_mp3_fptr);

    remove("temp.mp3");

    printf("Requested tag not found\n");

    return FAILURE;
}

