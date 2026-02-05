#include<stdio.h>
#include<stdlib.h>

int main()
{
  int choice;
  char filepath[300];
  char command[400];

while(1)
{

printf("\n==========================================\n");
printf(" Universal Audio Player (C)\n");
printf("========================================");
printf("\n1. Play Audio\n");
printf("Exit\n");
printf("Enter your choice : ");

scanf("%d",&choice);
fflush(stdin);

if(choice==1)
{
  printf("Enter audio file path : ");
  scanf(" %299[^\n]",filepath);

  // fgets(filepath,sizeof(filepath),stdin);
  // filepath[strcspn(filepath,"\n")]='\0';

  sprintf(command,"ffplay -nodisp -autoexit \%s\"",filepath);

  system(command);
}

else if(choice ==2)
{
  printf("Exiting player...\n");
  break;
}
else
{
  printf("Invalid choice! Try again.\n");
}
}
return 0;
}