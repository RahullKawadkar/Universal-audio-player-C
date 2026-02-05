#include <stdio.h>
#include <windows.h>
#include <string.h>
#include <time.h>

#define MAX_SONGS 100

int is_audio_file(const char *filename)
{
    const char *ext = strrchr(filename, '.');
    if (!ext) return 0;

    return (_stricmp(ext, ".mp3") == 0 ||
            _stricmp(ext, ".wav") == 0 ||
            _stricmp(ext, ".flac") == 0 ||
            _stricmp(ext, ".aac") == 0 ||
            _stricmp(ext, ".ogg") == 0);
}

void draw_progress_bar(int elapsed, int total)
{
    int barWidth = 20;
    float progress = (float)elapsed / total;
    int pos = (int)(barWidth * progress);

    printf("[");
    for (int i = 0; i < barWidth; i++)
    {
        if (i < pos)
            printf("#");
        else
            printf("-");
    }
    printf("]");
}


int main()
{
    char folderPath[300];
    char searchPath[350];
    WIN32_FIND_DATA findData;
    HANDLE hFind;

    char songs[MAX_SONGS][300];
    int songCount = 0;

    printf("Enter music folder path:\n");
    fgets(folderPath, sizeof(folderPath), stdin);

    // remove newline
    folderPath[strcspn(folderPath, "\n")] = '\0';

    // build search path: C:\Music\*
    sprintf(searchPath, "%s\\*", folderPath);

    hFind = FindFirstFile(searchPath, &findData);

    if (hFind == INVALID_HANDLE_VALUE)
    {
        printf("Invalid folder path.\n");
        return 1;
    }

    printf("\n===== AUDIO FILES =====\n");

    do
    {
        if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
        {
            if (is_audio_file(findData.cFileName))
            {
                strcpy(songs[songCount], findData.cFileName);
                printf("[%d] %s\n", songCount + 1, songs[songCount]);
                songCount++;
            }
        }
    }
    while (FindNextFile(hFind, &findData) && songCount < MAX_SONGS);

    FindClose(hFind);

    if (songCount == 0)
    {
        printf("No audio files found.\n");
    }

int choice;
char fullPath[400];
char command[600];

printf("\nSelect song number to play: ");
scanf("%d", &choice);

if (choice < 1 || choice > songCount)
{
    printf("Invalid selection.\n");
    return 0;
}

// Build full file path
sprintf(fullPath, "%s\\%s", folderPath, songs[choice - 1]);

/*
ffprobe command:
ffprobe -i "file" -show_entries format=duration -v quiet -of csv=p=0
*/

sprintf(command,
        "ffprobe -i \"%s\" -show_entries format=duration -v quiet -of csv=p=0 > duration.txt",
        fullPath);

// Run ffprobe
system(command);

// Read duration from file
FILE *fp = fopen("duration.txt", "r");
double durationSeconds = 0;

if (fp)
{
    fscanf(fp, "%lf", &durationSeconds);
    fclose(fp);
}

printf("Total Duration: %.2f minutes\n", durationSeconds / 60.0);

// Play audio
sprintf(command,"start /B ffplay -nodisp -autoexit -loglevel quiet \"%s\" 2>nul",fullPath);
system(command);

time_t startTime = time(NULL);
int elapsed = 0;
int totalSeconds = (int)durationSeconds;

printf("\nPlaying... Press Ctrl+C to stop\n");

while (elapsed < totalSeconds)
{
    time_t currentTime = time(NULL);
    elapsed = (int)difftime(currentTime, startTime);

    int min = elapsed / 60;
    int sec = elapsed % 60;

    // Clear line
   // printf("\r%-80s", " ");

    // Print time
    printf("\r[PLAYING] %02d:%02d / %02d:%02d ",
       min, sec,
       totalSeconds / 60, totalSeconds % 60);

    // Progress bar
    draw_progress_bar(elapsed, totalSeconds);

    fflush(stdout);
    Sleep(1000);
}


printf("\nPlayback finished.\n");


    return 0;
}
