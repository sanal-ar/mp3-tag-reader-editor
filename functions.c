#include "mp3_header.h"

int validate_cla(int argc, char *argv[], struct MP3 *mp3)
{
    if( argc == 1 )
    {
		printf("------------------------------------------------------------------------------\n");
		printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
		printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
		printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
		printf("To get help pass like : ./a.out --help\n");
		printf("------------------------------------------------------------------------------\n");

		return 0;
    }

    if( (strcmp(argv[1], "--help") == 0) )
    {
		printf("------------------------------->HELP<-----------------------------------------\n");
		printf("1. -v -> to view mp3 file contents\n");
		printf("2. -e -> to edit mp3 file contents\n");
		printf("\t\t2.1. -t -> to edit song title\n");
		printf("\t\t2.2. -a -> to edit artist name\n");
		printf("\t\t2.3. -A -> to edit album name\n");
		printf("\t\t2.4. -y -> to edit year\n");
		printf("\t\t2.5. -m -> to edit content\n");
		printf("\t\t2.6. -c -> to edit comment\n");
		printf("------------------------------------------------------------------------------\n");

		return 0; 
    }

    if(!strcmp(argv[1], "-v"))
    {
		if(argc != 3)
		{
			printf("------------------------------------------------------------------------------\n");
			printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
			printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
			printf("To get help pass like : ./a.out --help\n");
			printf("------------------------------------------------------------------------------\n");

			return 0;
		}
		
		int len = strlen(argv[2]);

		if (len < 4 || strcmp(argv[2] + len - 4, ".mp3") != 0)
		{
			printf("MP3 extension not found in file\n");
			return 0;
		}

			mp3->mp3_filename = argv[2];

			return VIEW;
    }
    
    else if(!strcmp(argv[1], "-e"))
    {
		if(argc != 5)
		{
			printf("------------------------------------------------------------------------------\n");
			printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
			printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
			printf("The changing_text need to be within double quotes\n");
			printf("To get help pass like : ./a.out --help\n");
			printf("------------------------------------------------------------------------------\n");
			
			return 0;		
		}

		if((strcmp(argv[2], "-t") != 0) && (strcmp(argv[2], "-a") != 0) && (strcmp(argv[2], "-A") != 0) && 
		(strcmp(argv[2], "-m") != 0) && (strcmp(argv[2], "-y") != 0) && (strcmp(argv[2], "-c") != 0))
		{
			printf("Please pass one of these -t/-a/-A/-m/-y/-c\n");
			return 0;
		}

		int len = strlen(argv[argc-1]);

		if (len < 4 || strcmp(argv[argc-1] + len - 4, ".mp3") != 0)
		{
			printf("MP3 extension not found in file\n");
			return 0;
		}

			mp3->mp3_filename = argv[argc - 1];

			return EDIT;
    }

	else
	{
		printf("------------------------------------------------------------------------------\n");
		printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
		printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
		printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
		printf("The changing_text need to be within double quotes\n");		
		printf("To get help pass like : ./a.out --help\n");
		printf("------------------------------------------------------------------------------\n");
		
		return 0;		
	}

}

void toggle_endianess(unsigned int *size)
{
	*size = ((*size & 0x000000FF) << 24) | ((*size & 0x0000FF00) << 8) |
        	((*size & 0x00FF0000) >> 8) | ((*size & 0xFF000000) >> 24);

}

