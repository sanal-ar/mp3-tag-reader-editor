#include "mp3_header.h"

int main(int argc, char *argv[])
{
    /* structure variable declaration */
    struct MP3 mp3;

    int ret = validate_cla(argc,argv,&mp3);

    if(ret == VIEW)
    {
	    if(view(&mp3) == 0)
        {
            fclose(mp3.org_mp3_fptr);
        }
    }

    else if(ret == EDIT)
    {
        if(edit(&mp3, argv) == 0)
        {
            fclose(mp3.dup_mp3_fptr);
            fclose(mp3.org_mp3_fptr);
        }
    }

    return 0;

}
