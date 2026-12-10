#ifndef MP3_HEADER_H
#define MP3_HEADER_H

#include <stdio.h>
#include <string.h>

#define VIEW 	1
#define EDIT 	2
#define SUCCESS 5
#define FAILURE 10

struct MP3
{
    char *mp3_filename;
    FILE *org_mp3_fptr;
    FILE *dup_mp3_fptr;
};

int validate_cla(int argc, char *argv[], struct MP3 *mp3);
int view(struct MP3 *mp3);
int edit(struct MP3 *mp3, char *argv[]);
void toggle_endianess(unsigned int *size);
void print_tag_data(struct MP3 *mp3, unsigned int size);
void tag_to_name(char *);

#endif
