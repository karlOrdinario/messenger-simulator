/*********************************************************************************************
This is to certify that this project is my own work, based on my personal efforts in studying and applying the 
concepts learned. I have constructed the functions and their respective algorithms and corresponding code by 
myself. The program was run, tested, and debugged by my own efforts. I further certify that I have not copied in 
part or whole or otherwise plagiarized the work of other students and/or persons.
 Karl Andrei Ordinario, 12209732 
*********************************************************************************************/
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <conio.h>
#include <time.h> 

typedef char string[50];

#define MAX_SIZE 31
#define MAX_USERL 40
#define MAX_LENGTH 50
#define MAX_MSGL 1000
#define MAX_ANSL 100
#define MAX_PASSL 20

struct UserInfo
{
    int UserID, QuestionID, MessagesSent;
    char UserN[MAX_USERL];
    char Name[MAX_LENGTH];
    char UserP[MAX_PASSL];
    char PersonalConnections[MAX_SIZE][MAX_USERL];
    char Description[MAX_MSGL];
    char Answer[MAX_ANSL];

};

/* lineCounter returns the number of lines a file has without including the first line which is the admin account.
 @return i which is the number of lines the file has.
 Pre-condition: Must have a csv file named UserDirectory.csv ready that has atleast one line*/

int lineCounter()
{
    FILE *fp = fopen("UserDirectory.csv","r");
    int i=0;
    if (fp==NULL)
    {
        perror("File does not exist");
        exit(1);
    }

    char line[1000];
    while(fgets(line, sizeof(line),fp))
    {
        i++;
    }

    return i;
}

/* messageLineCounter returns the number of lines a message file has.
 @param filename - string containing the filename of the file.
 @param pCount - the address where the number of modifications from capital to 
small are placed
 @return 1 if there is no file that exist with the given name.
 @return i returns the number of lines the file has.
 Pre-condition: The filename must be correct and given.
*/

int messageLineCounter(char filename[])
{
    FILE *fp = fopen(filename,"r");
    int i=0;
    if (fp==NULL)
    {
        return 1;
    }

    char line[1000];
    while(fgets(line, sizeof(line),fp))
    {
        i++;
    }
    fclose(fp);
    return i+1;
}

/* connectionLineCounter returns the number of lines a message file has.
 @param filename - string containing the filename of the file.
 @param pCount - the address where the number of modifications from capital to 
small are placed
 @return 1 if there is no file that exist with the given name.
 @return i returns the number of lines the file has.
 Pre-condition: The filename must be correct and given.
*/

int connectionLineCounter(char filename[])
{
    FILE *fp = fopen(filename,"r");
    int i=0;
    if (fp==NULL)
    {
        return 0;
    }

    char line[1000];
    while(fgets(line, sizeof(line),fp))
    {
        i++;
    }
    fclose(fp);
    return i;
}

/* questionID returns a random ID using the srand() function for the question and prints the qiestion
 @return nnum which is the random Question ID generated
 Pre-condition: none
*/

int questionID()
{

    srand(time(0));
    int nNum=rand()%10;

    switch (nNum)
    {
    case 0:
        printf("What is your favorite color: ");
        break;
    
    case 1:
        printf("What is your favorite food: ");
        break;
    
    case 2:
        printf("What is your favorite pet: ");
        break;
    
    case 3:
        printf("What is your favorite song: ");
        break;

    case 4:
        printf("What is your favorite subject in school: ");
        break;

    case 5:
        printf("Who is your favorite person: ");
        break;

    case 6:
        printf("Which Country would you to travel to someday: ");
        break;

    case 7:
        printf("When was the best day of your life so far: ");
        break;

    case 8:
        printf("Where do you want to study: ");
        break;

    case 9:
        printf("What is your favorite city: ");
        break;
    
    default:
    printf("Which University do you go to: ");
        break;
    }
    return nNum;
}

/* questioninput gives the string parameter Question the question using the given QID or Question ID
 @param QID - Question ID of the user
 @param Question - A string that will contain the Question of the Question ID
 Pre-condition: none
*/

void questioninput(int QID, char Question[])
{
    switch (QID)
    {
    case 0:
        strcpy(Question,"What is your favorite color?");
        break;
    
    case 1:
        strcpy(Question,"What is your favorite food?");
        break;
    
    case 2:
        strcpy(Question,"What is your favorite pet?");
        break;
    
    case 3:
        strcpy(Question,"What is your favorite song?");
        break;

    case 4:
        strcpy(Question,"What is your favorite subject in school?");
        break;

    case 5:
        strcpy(Question,"Who is your favorite person?");
        break;

    case 6:
        strcpy(Question,"Which Country would you to travel to someday?");
        break;

    case 7:
        strcpy(Question,"When was the best day of your life so far?");
        break;

    case 8:
        strcpy(Question,"Where do you want to study?");
        break;

    case 9:
        strcpy(Question,"What is your favorite city?");
        break;
    
    default:
        strcpy(Question,"Which University do you go to?");
        break;
    }
}

/* addToDirectory is a function that appends the UserDirectory.csv file using values from a structure
 @param UserInfo - A structure filled with the data of the user
 Pre-condition: UserInfo must have all the data needed for it to be appended properly. The data must also not contain any commas as it will
 destroy the formatting
*/

void addToDirectory(struct UserInfo UserInfo[])
{
    FILE *fp;
    int temp;

    temp = UserInfo[0].UserID+1223500;

    fp = fopen("UserDirectory.csv", "a");

    fprintf(fp, "%d,%d,%s,%s,%s,%s\n", temp, UserInfo[0].QuestionID, UserInfo[0].Name, UserInfo[0].UserN, UserInfo[0].UserP
    , UserInfo[0].Answer);
	
    fclose(fp);
}

/* InputValue inputs values from a file to the array of structures which is UserInfo 
 @param UserInfo - An array of structures that is to be filled/updated with data from the file
 Pre-condition: The file must have at least one line of formatted data
*/

void inputValue(struct UserInfo UserInfo[])
{
    FILE *fp = fopen("UserDirectory.csv","r");
    int i=0, j=0;
    if (fp==NULL)
    {
        perror("File does not exist");
        exit(1);
    }
    char line[1000];
    while(fgets(line, sizeof(line),fp))
    {
        char *token;

        token = strtok(line, ",");

        while(token!=NULL)
        {
            
            if(j==0&&token!=NULL)
            {
                UserInfo[i].UserID=atoi(token);
                token = strtok(NULL,",");
                j++;
            }
            if(j==1&&token!=NULL)
            {
                UserInfo[i].QuestionID=atoi(token);
                token = strtok(NULL,",");
                j++;
            }
            if(j==2&&token!=NULL)
            {
                strcpy(UserInfo[i].Name,token);
                token = strtok(NULL,",");
                j++;
            }
            if(j==3&&token!=NULL)
            {
                strcpy(UserInfo[i].UserN,token);
                token = strtok(NULL,",");
                j++;
            }
            if(j==4&&token!=NULL)
            {
                strcpy(UserInfo[i].UserP,token);
                token = strtok(NULL,",");
                j++;
            }
            if(j==5&&token!=NULL)
            {
                strcpy(UserInfo[i].Answer,token);
                token = strtok(NULL,",");
                j=0;
            }
        }
        i++;
    }
    fclose(fp);
}

/* AppendSPMessage Appends or creates a file to include a new line of data of a message for the sender
 @param index - index of the Sender of the message
 @param ReceiverIndex - Index of the receiver
 @param Message - a string that contains the message of the user
 @param UserInfo - array of structures that has the data of the users
 Pre-condition: the message must have no commas since it will destroy the format.
*/

void AppendSPMessage(int index, int ReceiverIndex, char Message[], struct UserInfo UserInfo[])
{
    FILE *fp;

    char temp[100];
    strcpy(temp,UserInfo[index].UserN);

    fp = fopen(strcat(temp,"-sent.txt"),"a");

    UserInfo[index].MessagesSent=messageLineCounter(temp);

    int messageID = (UserInfo[index].UserID*100)+UserInfo[index].MessagesSent;

    fprintf(fp, "%s,%s,%d,%s\n", UserInfo[index].UserN,UserInfo[ReceiverIndex].UserN,messageID,Message);

    fclose(fp);
}

/* AppendSPMessage Appends or creates a file to include a new line of data of a message for the receiver
 @param index - index of the Sender of the message
 @param ReceiverIndex - Index of the receiver
 @param Message - a string that contains the message of the user
 @param UserInfo - array of structures that has the data of the users
 Pre-condition: the message must have no commas since it will destroy the format.
*/

void AppendRPMessage(int index, int ReceiverIndex, char Message[], struct UserInfo UserInfo[])
{
    FILE *fp;

    char temp[100];
    strcpy(temp,UserInfo[ReceiverIndex].UserN);

    fp = fopen(strcat(temp,"-inbox.txt"),"a");

    UserInfo[index].MessagesSent=messageLineCounter(temp);
    
    int messageID = (UserInfo[index].UserID*100)+UserInfo[index].MessagesSent;

    fprintf(fp, "%s,%s,%d,%s\n", UserInfo[index].UserN,"[PM]",messageID,Message);

    fclose(fp);
}

/* createDescriptionfile creates/appends a file for the user's description
 @param index - User's index needed for finding him in the array
 @param UserInfo - an array of structs that contains data needed for the file
 Pre-condition: The message must have no commas as it will destroy the format.
*/

void createDescriptionfile(int index, struct UserInfo UserInfo[])
{
    FILE *fp;

    char filename[100];

    strcpy(filename,UserInfo[index].UserN);

    strcat(filename,"-descript.txt");

    fp = fopen(filename,"w");

    fprintf(fp, "%s", UserInfo[index].Description);

    fclose(fp);
}

/* inputUserDescription Inputs the user's description from a file by either it's default description or personal one
 @param UserInfo - an array of structs that will contain the data given by the file
 Pre-condition: The message part of the file must have no comma otherwise it will be read wrong.
*/

void inputUserDescription(struct UserInfo UserInfo[])
{
    int i, linecount = lineCounter();
    FILE *fp;

    for(i=1;i<linecount;i++)
    {
        char filename[100];

        strcpy(filename,UserInfo[i].UserN);
        strcat(filename,"-descript.txt");

        fp = fopen(filename,"r");
        if(fp == NULL)
        {
            strcpy(UserInfo[i].Description,"DEFAULT USER");
        }

        else
        {
            fscanf(fp, "%s", UserInfo[i].Description);
        }
        
    }
    fclose(fp);
}

/* createConnectionsfile creates/appends a file for the user's Personal Connections
 @param index - User's index needed for finding him in the array
 @param UserInfo - an array of structs that contains data needed for the file
 @param chosenIndex - The index of the user that the user added to his personal connections
 Pre-condition: None
*/

void createConnectionsfile(int index, struct UserInfo UserInfo[], int chosenIndex)
{
    FILE *fp;

    char filename[100];

    strcpy(filename,UserInfo[index].UserN);

    strcat(filename,"-PConnections.txt");

    fp = fopen(filename,"a");

    fprintf(fp, "%s\n", UserInfo[chosenIndex].UserN);

    fclose(fp);
}

/* inputConnections Inputs the user's personal connections from a file to the personal connections part of the users structure
 @param UserInfo - an array of structs that will contain the data given by the file
 Pre-condition: None
*/

void inputConnections(struct UserInfo UserInfo[])
{
    int i, linecount = lineCounter();
    FILE *fp;

    for(i=1;i<linecount;i++)
    {
        char filename[100];

        strcpy(filename,UserInfo[i].UserN);
        strcat(filename,"-PConnections.txt");

        fp = fopen(filename,"r");
        if(fp != NULL)
        {
            char line[1000];
            int j=0;
            while(fgets(line,sizeof(line),fp))
            {
                line[strlen(line)-1]='\0';
                strcpy(UserInfo[i].PersonalConnections[j],line);
                j++;
            }
        }
    }
    fclose(fp);


}

/* PrintMainPage returns the number Input of the user after showing him the main page and asking him what his choice is
 @param *nInput - a pointer intege that will contain the user's input
 Pre-condition: None
*/

void printMainPage(int *nInput)
{
    int i;
    for(i=0; i!=-1;)
    {
    system("CLS");
    printf("[WELCOME TO GUMMIPHONE!]\n");
    printf("[1] Create Account\n[2] Log In\n[3] Recover\n[4] Admin Module\n");
    printf("Enter your choice: ");

    scanf("%d", nInput);
    fflush(stdin);
    if (*nInput>0&&*nInput<5)
    i=-1;
    else
    printf("Invalid Input!");
    }
}

/* createAccount is a function that creates a new account for the user and stores it in a file
 @param UserInfo - array of structures used both as a placeholder and to double check for imitation for the new account
 Pre-condition: user has to input 1 in printMainPage
*/

void createAccount(struct UserInfo UserInfo[]) // change the 1 index to something proper
{
    int i, j;
    char temp[20];
    system("CLS");
    printf("[Create Account]\n");
    UserInfo[0].UserID=lineCounter();
    printf("Enter your Name: "); // Optional: add function where the system asks the user if is this you(shows username)
    fflush(stdin);
    fgets(UserInfo[0].Name,sizeof(UserInfo[0].Name),stdin);
    UserInfo[0].Name[strlen(UserInfo[0].Name)-1]='\0';
    if(strlen(UserInfo[0].Name)>100)
    {
        for(i=0; i!=1;)
        {
            fflush(stdin);
            system("CLS");
            printf("[Too Long! Please Retry]\n");
            printf("Enter your name(100 Max): ");
            scanf("%s", UserInfo[0].Name);
            if(strlen(UserInfo[0].Name)<21)
            i=1;
        }
    }
    system("CLS");
    printf("[Create Account]\n");
    printf("Enter your Username(40 Max): "); // temporary only, add function to check whether username already exists
    scanf("%s", UserInfo[0].UserN);

    if(strlen(UserInfo[0].UserN)>40)
    {
        for(i=0; i!=1;)
        {
            fflush(stdin);
            system("CLS");
            printf("[Invalid Name! Please Retry]\n");
            printf("Enter your Username(40 Max): ");
            scanf("%s", UserInfo[0].UserN);
            if(strlen(UserInfo[0].UserN)<41)
            i=1;
        }
    }

    for(j=1;j<UserInfo[0].UserID;j++)
    {
        if(strcmp(UserInfo[0].UserN,UserInfo[j].UserN)==0||atoi(UserInfo[0].UserN)==UserInfo[j].UserID||
        strcmp(UserInfo[0].UserN,"AdminKarl")==0||strcmp(UserInfo[0].UserN,"1223500")==0)
        {
            fflush(stdin);
            system("CLS");
            printf("[Username Taken! Please Retry]\n");
            printf("Enter your Username(40 Max): ");
            scanf("%s", UserInfo[0].UserN);
            j=1;
        }
    }

    for(i=0; i!=2;)
    {
        system("CLS");
        printf("[Create Account]\n");
        printf("Enter your Password(20 Max): "); // temporary only, add encryption and format
        scanf("%s", UserInfo[0].UserP);

        if(strlen(UserInfo[0].UserP)>20)
        {
            for(i=0; i!=1;)
            {
                fflush(stdin);
                system("CLS");
                printf("[Invalid Password! Please Retry]\n");
                printf("Enter your Password(20 Max): ");
                scanf("%s", UserInfo[0].UserP);
                if(strlen(UserInfo[0].UserP)<21)
                i=1;
            }
        }
        system("CLS");
        printf("[Create Account]\n");
        printf("Re-enter your Password: ");
        scanf("%s", temp);
        if (strcmp(temp, UserInfo[0].UserP)!=0)
        {
            int j;
            char response;
            for(j=1; j!=0;j++)
            {
                printf("[Wrong Password!]\n");
                printf("Re-enter your Password: ");
                scanf("%s", temp);
                if (strcmp(temp, UserInfo[0].UserP)==0)
                {
                j=-1;
                i=2;
                }
                if(j>5)
                {
                printf("Would you like to renew your Password?(Y/N): ");
                fflush(stdin);
                scanf("%c", &response);
                if(response=='Y'||response=='y')
                {
                    j=-1;
                }
                }
            }
        }
        else
        i=2;
    }
    system("CLS");
    printf("[Create Account]\n");
    UserInfo[0].QuestionID = questionID();
    fflush(stdin);
    fgets(UserInfo[0].Answer,sizeof(UserInfo[0].Answer),stdin);
    UserInfo[0].Answer[strlen(UserInfo[0].Answer)-1]='\0';
    system("CLS");
    printf("[Create Account]\n");
    printf("Account Successfuly created!"); // Temporary, add function that asks user if they want to proceed to Log In

    addToDirectory(UserInfo);
    inputValue(UserInfo);
}

/* logIn is a function that Logs In the user's account and returns the user's index
 @param UserInfo - array of structures used used to verify the user's input
 Pre-condition: user has to input 2 in printMainPage
*/

int logIn(struct UserInfo UserInfo[])
{
    int i=0, j, nChecker=-1, UserNum=lineCounter();
    char UserName[MAX_USERL],Password[MAX_PASSL];
    system("CLS");
    printf("[Log In]\n");
    printf("Enter your Username: ");
    scanf("%s", UserName);
    for(j=0;j>=0;j++)
    {
        for(i=1; i<UserNum&&nChecker==-1; i++)
        {
            if(strcmp(UserInfo[i].UserN,UserName)==0)
            {
                nChecker=1;
                i--;
            }
        }

        if(nChecker==-1)
        {
            fflush(stdin);
            system("CLS");
            printf("[No User, Try again!]\n");
            printf("Enter your Username: ");
            scanf("%s", UserName);
        }
        else
        {
            j=-3;
        }
    }
    fflush(stdin);
    system("CLS");
    printf("[Log In]\n");
    printf("Enter your Password: ");
    scanf("%s", Password);
    for(j=0,nChecker=-1;nChecker==-1; j++)
    {
        if(strcmp(Password,UserInfo[i].UserP)==0)
        {
            nChecker=1;
        }
        if(nChecker==-1)
        {
            fflush(stdin);
            system("CLS");
            printf("[Wrong Password! Try Again!]\n");
            printf("Enter your Password: ");
            scanf("%s", Password);
        }
    }
    return i;
}

/* viewUsers is a function that lets you see all the viewers and some of their details while 
also asking you if you would like to add or message them
 @param index - index of the user
 @param UserInfo - array of structs needed to show how the users
 Pre-condition: user has to input 8 in the usermodule fuction
*/

void viewUsers(int index,struct UserInfo UserInfo[])//
{
    int ChosenIndex, i, j, nInput, Checkerplus=-1, Checker=0, CurrentUsers=lineCounter();
    for(;Checkerplus==-1;)
    {
        char Input[MAX_USERL];
        system("CLS");
        printf("[ViewAllUsers]\n");
        for(i=1; i<CurrentUsers;i++)
        {
            if(strcmp(UserInfo[index].UserN,UserInfo[i].UserN)!=0)
            {
                printf("[User Number %d] %s\n", i, UserInfo[i].UserN);
            }
        }
        printf("-End of List-\n");
        printf("Input username to see details or (Exit) to return to menu: ");
        scanf("%s", Input);

        if(strcmp(Input,"Exit")!=0&&strcmp(Input,"exit")!=0)
        {
            for(;Checker==0;)
            {
                for(j=1; j<CurrentUsers&&Checker==0; j++)
                {
                    if(strcmp(Input,UserInfo[j].UserN)==0)
                    {
                        ChosenIndex=j;
                        Checker=1;
                    }
                }
                if(Checker==0)
                {
                    printf("Invalid Input! Try again: ");
                    scanf("%s", Input);
                }
            }
            fflush(stdin);
            system("CLS");
            printf("[User %d]\n", ChosenIndex);
            printf("Username: %s\n", UserInfo[ChosenIndex].UserN);
            printf("Real Name: %s\n", UserInfo[ChosenIndex].Name);
            printf("Description: %s\n\n", UserInfo[ChosenIndex].Description);
            printf("[1] Add to personal connections [2] Send a private message\n");
            printf("Enter your choice: ");
            scanf("%d", &nInput);

            switch (nInput)
            {
            case 1:
                createConnectionsfile(index,UserInfo,ChosenIndex);
                inputConnections(UserInfo);
                char finalchoice;
                fflush(stdin);
                printf("User Successfully Added!\n");
                printf("Input any letter to continue: ");
                scanf("%c", &finalchoice);
                if(finalchoice=='d')
                {
                    printf("Congratulations you found an easter egg!");
                }
                break;
            case 2:
                char Message[MAX_MSGL], choice, temp[100];
                int Checker=-1, ReceiverIndex;

                ReceiverIndex = ChosenIndex;

                strcpy(temp,UserInfo[index].UserN);
                strcat(temp,"-sent.txt");
                UserInfo[index].MessagesSent=messageLineCounter(temp);
                system("CLS");
                printf("[Private Message]\n");
                if(UserInfo[index].MessagesSent<34)
                {
                    printf("You Have %d Messages Left\n", 34-UserInfo[index].MessagesSent);
                    
                    for(Checker=-1;Checker==-1;)
                    {
                        system("CLS");
                        printf("[Private Message]\n");
                        printf("Recipient: %s\n", UserInfo[ReceiverIndex].UserN);
                        printf("Message(1000 Max): ");
                        fflush(stdin);
                        fgets(Message,sizeof(Message),stdin);
                        Message[strlen(Message)-1]='\0';
                        fflush(stdin);
                        printf("Send or Renew Message(Y for Send N for Renew): ");
                        scanf("%c", &choice);
                        fflush(stdin);
                        if(choice=='Y'||choice=='y')
                        {
                            Checker=1;
                            AppendSPMessage(index,ReceiverIndex,Message,UserInfo);
                            AppendRPMessage(index,ReceiverIndex,Message,UserInfo);
                        }
                    }
                }
                else
                {
                    char MaxedInput;
                    printf("[You have reached the maximum Amount of Messages. Kindly wait for the next Update]\n");
                    printf("Input any letter to continue: ");
                    scanf("%c", &MaxedInput);
                    if(MaxedInput=='k')
                    {
                        printf("You've found an easter egg!");
                    }
                    Checkerplus=1;
                }
                break;
            
            default:
                break;
            }
        }
        else
        Checkerplus=1;
    }
}

/* composePMessage composes a message for the recipient while also creating files for 
the both of them(sent for the sender and inbox for the recipient)
 @param index - index of the user
 @param UserInfo - used to find a recipient and double checks if it exists
 Pre-condition: user has to input 1 in usermodule
*/

void composePMessage(int index, struct UserInfo UserInfo[])
{
    char Receiver[MAX_USERL], Message[MAX_MSGL], choice, temp[100];
    int i, j, Checker=-1, CurrentUsers=lineCounter(), ReceiverIndex;

    strcpy(temp,UserInfo[index].UserN);
    strcat(temp,"-sent.txt");
    UserInfo[index].MessagesSent=messageLineCounter(temp);
    system("CLS");
    printf("[Private Message]\n");
    if(UserInfo[index].MessagesSent<34)
    {
        printf("You Have %d Messages Left\n", 34-UserInfo[index].MessagesSent);
        printf("Input Your Recipient(Username): ");
        fflush(stdin);
        scanf("%s", Receiver);
        for(j=0,Checker=-1;Checker==-1;j++)
        {
            for(i=1;i<CurrentUsers&&Checker==-1;i++)
            {
                if(strcmp(Receiver,UserInfo[i].UserN)==0)
                {
                    ReceiverIndex=i;
                    Checker=1;
                }
            }
            if(Checker==-1)
            {
                system("CLS");
                printf("[Private Message]\n");
                printf("Invalid Username. Try again: ");
                fflush(stdin);
                scanf("%s", Receiver);
            }
        }
        for(Checker=-1;Checker==-1;)
        {
            system("CLS");
            printf("[Private Message]\n");
            printf("Recipient: %s\n", UserInfo[ReceiverIndex].UserN);
            printf("Message(1000 Max): ");
            fflush(stdin);
            fgets(Message,sizeof(Message),stdin);
            Message[strlen(Message)-1]='\0';
            fflush(stdin);
            printf("Send or Renew Message(Y for Send N for Renew): ");
            scanf("%c", &choice);
            fflush(stdin);
            if(choice=='Y'||choice=='y')
            {
                Checker=1;
                AppendSPMessage(index,ReceiverIndex,Message,UserInfo);
                AppendRPMessage(index,ReceiverIndex,Message,UserInfo);
            }
        }
    }
    else
    {
        char MaxedInput;
        printf("[You have reached the maximum Amount of Messages. Kindly wait for the next Update]\n");
        printf("Input any letter to continue: ");
        scanf("%c", &MaxedInput);
        if(MaxedInput=='k')
        {
            printf("You've found an easter egg!");
        }
    }
}

/* sentPM is a function that shows all the Personal Messages sent by the user
 @param index - index of the user
 @param UserInfo - Used to find the recipient and sender of the message
 Pre-condition: user has to input 1 in sentMessages
*/

void sentPM(int index, struct UserInfo UserInfo[])
{
    fflush(stdin);
    char temp[100], tempSender[MAX_USERL], tempReceiver[MAX_USERL], tempMess[MAX_MSGL], easteregg;
    int tempMSGID;
    strcpy(temp,UserInfo[index].UserN);

    FILE *fp;

    fp = fopen(strcat(temp,"-sent.txt"),"r");

    if (fp==NULL)
    {
        perror("File does not exist");
        exit(1);
    }

    system("CLS");
    printf("[Sent Personal Messages]\n");

    char line[1000];
    while(fgets(line,sizeof(line),fp))
    {
        strcpy(tempSender,strtok(line,","));
        strcpy(tempReceiver,strtok(NULL,","));
        tempMSGID=atoi(strtok(NULL,","));
        strcpy(tempMess,strtok(NULL,","));
        

        if(strcmp(UserInfo[index].UserN,tempSender)==0)
        {
            printf("Recipient and Message ID: %s [%d]\n", tempReceiver, tempMSGID);
            printf("Message: %s\n\n", tempMess);
        }
        
    }
    printf("-End of List-\n");
    printf("input any key to return to options: ");
    fflush(stdin);
    scanf("%c",&easteregg);
    if(easteregg=='a')
    {
        printf("Congrats you found an easter egg!");
    }
}

/* sentPM is a function that let's you choose which type of messages you want to see
 @param index - index of the user
 @param UserInfo - Used to find the recipient and sender of the message
 Pre-condition: user may only enter 1 and 4 as the others aren't finished
*/

void sentMessages(int index, struct UserInfo UserInfo[])
{
    int nInput, nChecker;

    for(nChecker=-1;nChecker==-1;)
    {
        system("CLS");
        printf("[Sent Messages]\n");
        printf("[1] Sent Personal Messages\n[2] Sent Group Messages\n[3] Sent Announcements\n[4] Back to Menu\n");
        printf("Input your Choice: ");
        scanf("%d", &nInput);

    
        switch (nInput)
        {
        case 1:
            sentPM(index,UserInfo);
            break;

        case 2:
            
            break;

        case 3:
            
            break;

        case 4:
            nChecker=1;
            break;
        
        default:
            printf("Invalid Input!");
            break;
        }
    }
}

/* sentPM is a function that let's you choose which type of messages you that you received that you want to see
 @param index - index of the user
 @param UserInfo - Used to find the recipient and sender of the message
 Pre-condition: may only enter 3 as it isn't finished
*/

void viewInbox(int index, struct UserInfo UserInfo[]) // Not Finished
{
    int nInput, nChecker;

    for(nChecker=-1;nChecker==-1;)
    {
        system("CLS");
        printf("[Received Messages]\n");
        printf("[1] Personal Messages\n[2] Group Messages\n[3] Back to Menu\n");
        printf("Input your Choice: ");
        scanf("%d", &nInput);

    
        switch (nInput)
        {
        case 1:
            break;

        case 2:
            
            break;

        case 3:
            nChecker=1;
            break;
        
        default:
            printf("Invalid Input!");
            break;
        }
    }
}

/* UpdateDirectory Updates the directory file by writing and appending in it using an array of structures
 @param UserInfo - contains the Data Necessary to update the file
 Pre-condition: UserInfo must be have at least one line's worth of data
*/

void UpdateDirectory(struct UserInfo UserInfo[])
{
    FILE *fp;
    int i, linecount=lineCounter();

    for(i=0; i<linecount+1; i++)
    {
        if(i==0)
        {
            fp = fopen("UserDirectory.csv", "w");

            fprintf(fp, "%d,%d,%s,%s,%s,%s", UserInfo[0].UserID, UserInfo[0].QuestionID, UserInfo[0].Name, UserInfo[0].UserN, UserInfo[0].UserP
            , UserInfo[0].Answer);
        }
        else
        {
            fp = fopen("UserDirectory.csv", "a");

            fprintf(fp, "%d,%d,%s,%s,%s,%s", UserInfo[i].UserID, UserInfo[i].QuestionID, UserInfo[i].Name, UserInfo[i].UserN, UserInfo[i].UserP
            , UserInfo[i].Answer);
        }
    }

    fclose(fp);
}

/* modifyASecurity lets the users modify their account's password and answer while also updating the file after.
 @param index - index of the user
 @param UserInfo - Used to show the current data and used to update the file
 Pre-condition: The updated data must not contain any commas as it will destroy the format
*/

void modifyASecurity(int index, struct UserInfo UserInfo[])
{
    int nInput, nChecker=-1, i;
    char tempPass[MAX_PASSL], tempNewPass[MAX_PASSL];
    

    for(;nChecker==-1;)
    {
        system("CLS");
        printf("[Modify Account Security]\n");
        printf("[1] Modify Password\n[2] Modify Answer to Question\n[3] Back to Menu\n");
        printf("Input your choice: ");
        scanf("%d", &nInput);
        fflush(stdin);

        switch (nInput)
        {
        case 1:
            int checker1=-1,checker2=-1,checker3=-1,j;
            char Reentry[MAX_PASSL];
            system("CLS");
            printf("[Modify Account Security]\n");
            printf("Input your Old Password: ");
            scanf("%s", tempPass);
            for(i=0;checker1==-1;i++)
            {
                if(strcmp(tempPass,UserInfo[index].UserP)==0)
                {
                    checker1=1;
                }

                if(i>4&&checker1==-1)
                {
                    fflush(stdin);
                    char choice;
                    system("CLS");
                    printf("[Wrong Password! Try Again!]\n");
                    printf("Would you like to cancel?(press y this will move you back to the options): ");
                    scanf("%c", &choice);
                    fflush(stdin);
                    if(choice=='y'||choice=='Y')
                    {
                        break;
                    }
                }

                if(checker1==-1)
                {
                    fflush(stdin);
                    system("CLS");
                    printf("[Wrong Password! Try Again!]\n");
                    printf("Input your Old Password: ");
                    scanf("%s", tempPass);
                    fflush(stdin);
                }
            }
            system("CLS");
            printf("[Modify Account Security]\n");
            printf("Input your New Password(%d max): ", MAX_PASSL);
            scanf("%s", tempNewPass);
            for(j=0;checker2==-1;j++)
            {
                if(strlen(tempNewPass)>MAX_PASSL)
                {
                    system("CLS");
                    printf("[Password too long! Try Again]\n");
                    printf("Input your New Password(%d max): ", MAX_PASSL);
                    scanf("%s", tempNewPass);
                }

                else
                {
                    checker2=1;
                }
            }
            system("CLS");
            printf("[Modify Account Security]\n");
            printf("Re-Enter your New Password: ");
            scanf("%s", Reentry);
            for(;checker3==-1;)
            {
                if(strcmp(Reentry,tempNewPass)!=0)
                {
                    system("CLS");
                    printf("[Wrong Password! Try Again!]\n");
                    printf("Re-Enter your New Password: ");
                    scanf("%s", Reentry);
                }

                else
                {
                checker3=1;
                strcpy(UserInfo[index].UserP,tempNewPass);
                }
            }

            UpdateDirectory(UserInfo);

            char returnback;
            printf("[Password Successfully Changed!]\n");
            printf("Input any letter to return to options: ");
            fflush(stdin);
            scanf("%c", &returnback);
            if(returnback=='r')
            {
                printf("Congrats you've found an easter egg!");
            }


            break;
        case 2:
            char Question[40], answer, tempAns[MAX_ANSL], tempReentry[MAX_ANSL];
            questioninput(UserInfo[index].QuestionID, Question);

            system("CLS");
            printf("[Modify Answer to Question]\n");
            printf("Question: %s\n", Question);
            printf("Your Current Answer: %s", UserInfo[index].Answer);
            printf("Input Y to change: ");
            fflush(stdin);
            scanf("%c", &answer);
            if(answer=='y'||answer=='Y')
            {
                int checker1=-1, checker2=-1;
                system("CLS");
                printf("[Modify Answer to Question]\n");
                printf("Question: %s\n", Question);
                printf("Input your new answer(%d max): ", MAX_ANSL);
                fflush(stdin);
                fgets(tempAns,sizeof(tempAns),stdin);
                for(;checker1==-1;)
                {
                    if(strlen(tempAns)>MAX_ANSL)
                    {
                        system("CLS");
                        printf("[Answer too long! Try again!]\n");
                        printf("Question: %s\n", Question);
                        printf("Input your new answer(%d max): ", MAX_ANSL);
                        fflush(stdin);
                        fgets(tempAns,sizeof(tempAns),stdin);
                    }

                    else
                    {
                        checker1=1;
                    }
                }
                system("CLS");
                printf("[Modify Answer to Question]\n");
                printf("Question: %s\n", Question);
                printf("Re-enter your new answer(%d max): ", MAX_ANSL);
                fflush(stdin);
                fgets(tempReentry,sizeof(tempReentry),stdin);
                fflush(stdin);
                for(;checker2==-1;)
                {
                    if(strcmp(tempAns,tempReentry)!=0)
                    {
                        system("CLS");
                        printf("[Wrong Answer! Try Again]\n");
                        printf("Question: %s\n", Question);
                        printf("Re-enter your new answer(%d max): ", MAX_ANSL);
                        fflush(stdin);
                        fgets(tempReentry,sizeof(tempReentry),stdin);
                        fflush(stdin);
                    }

                    else
                    {
                        checker2=1;
                        strcpy(UserInfo[index].Answer,tempReentry);
                    }
                }
                UpdateDirectory(UserInfo);

                char any;
                system("CLS");
                printf("[Answer Successfully Changed!]\n");
                printf("Input any letter to continue: ");
                fflush(stdin);
                scanf("%c", &any);
                fflush(stdin);
                if(any=='l'||any=='l')
                {
                    printf("Congratulations! You've found an easter egg!");
                }
            }
            break;
        case 3:
            nChecker=1;
            break;
        
        default:
            break;
        }
    }
}

/* modifyASecurity lets the users modify their account's name and description while also updating the file after.
 @param index - index of the user
 @param UserInfo - Used to show the current data and used to update the file
 Pre-condition: The updated data must not contain any commas as it will destroy the format
*/

void modifyPContents(int index, struct UserInfo UserInfo[])
{
    char tempnewName[MAX_LENGTH], tempnewDescript[MAX_MSGL];
    int nchecker=-1, checker1=-1, checker2=-1, checker3=-1, nInput;

    for(;nchecker==-1;)
    {
        fflush(stdin);
        system("CLS");
        printf("[Modify Personal Contents]\n");
        printf("Current Name: %s\n", UserInfo[index].Name);
        printf("Description: %s\n", UserInfo[index].Description);
        printf("[1] Modify Name\n[2] Modify Description\n[3] Back to Menu\n");
        printf("Input your choice: ");
        scanf("%d", &nInput);
        fflush(stdin);
        switch (nInput)
        {
        case 1:
            for(;checker1==-1;)
            {
                int lengthchecker=-1;
                system("CLS");
                printf("[Modify Name]\n");
                printf("Current Name: %s\n", UserInfo[index].Name);
                printf("Enter your new name: ");
                fflush(stdin);
                fgets(tempnewName,sizeof(tempnewName),stdin);
                tempnewName[strlen(tempnewName)-1]='\0';
                fflush(stdin);
                for(;lengthchecker==-1;)
                {
                    if(strlen(tempnewName)>MAX_USERL)
                    {
                        system("CLS");
                        printf("[Entry too long! Try Again!]\n");
                        printf("Current Name: %s\n", UserInfo[index].Name);
                        printf("Enter your new name: ");
                        fflush(stdin);
                        fgets(tempnewName,sizeof(tempnewName),stdin);
                        tempnewName[strlen(tempnewName)-1]='\0';
                        fflush(stdin);
                    }

                    else
                    {
                        char choice;
                        system("CLS");
                        printf("[Modify Name]\n");
                        printf("New Name: %s\n", tempnewName);
                        printf("input (y) to confirm and (n) to renew: ");
                        fflush(stdin);
                        scanf("%c", &choice);
                        fflush(stdin);
                        if(choice=='y'||choice=='Y')
                        {
                            lengthchecker=1;
                        }
                        if(choice=='n'||choice=='N')
                        {
                            system("CLS");
                            printf("[Renew]\n");
                            printf("Current Name: %s\n", UserInfo[index].Name);
                            printf("Enter your new name: ");
                            fflush(stdin);
                            fgets(tempnewName,sizeof(tempnewName),stdin);
                            tempnewName[strlen(tempnewName)-1]='\0';
                            fflush(stdin);
                        }
                    }
                }
                char tempPass[MAX_PASSL];
                system("CLS");
                printf("[Verification]\n");
                printf("Input your password: ");
                fflush(stdin);
                scanf("%s", tempPass);
                for(;checker2==-1;)
                {
                    if(strcmp(tempPass,UserInfo[index].UserP)!=0)
                    {
                        system("CLS");
                        printf("[Wrong Password! Try Again!]\n");
                        printf("Input your password: ");
                        scanf("%s", tempPass);
                    }

                    else
                    {
                        fflush(stdin);
                        char finalchoice;
                        strcpy(UserInfo[index].Name,tempnewName);
                        UpdateDirectory(UserInfo);
                        system("CLS");
                        printf("[Name Updated Successfuly!]\n");
                        printf("Input any letter to continue: ");
                        scanf("%c", &finalchoice);
                        if(finalchoice=='a')
                        {
                            printf("Congratulations you found an easter egg!");
                        }
                        checker1=1;
                        checker2=1;
                    }
                }
            }
            break;

        case 2:
            system("CLS");
            printf("[Modify Description]\n");
            printf("Current Description: %s\n", UserInfo[index].Description);
            printf("Enter your new Description: ");
            fflush(stdin);
            fgets(tempnewDescript,sizeof(tempnewDescript),stdin);
            tempnewDescript[strlen(tempnewDescript)-1]='\0';
            fflush(stdin);
            for(;checker3==-1;)
            {
                if(strlen(tempnewDescript)>MAX_MSGL)
                {
                    system("CLS");
                    printf("[Description too long! Try Again!]\n");
                    printf("Current Description: %s\n", UserInfo[index].Description);
                    printf("Enter your new Description: ");
                    fflush(stdin);
                    fgets(tempnewDescript,sizeof(tempnewDescript),stdin);
                    tempnewDescript[strlen(tempnewDescript)-1]='\0';
                    for(;checker3==-1;)
                    fflush(stdin);
                }
                
                else
                {
                    char choice;
                    system("CLS");
                    printf("[Modify Description]\n");
                    printf("New Description: %s\n", tempnewDescript);
                    printf("input (y) to confirm and (n) to renew: ");
                    fflush(stdin);
                    scanf("%c", &choice);
                    fflush(stdin);
                    if(choice=='y'||choice=='Y')
                    {
                        checker3=1;
                    }
                    if(choice=='n'||choice=='N')
                    {
                        system("CLS");
                        printf("[Renew]\n");
                        printf("Current Name: %s\n", UserInfo[index].Name);
                        printf("Enter your new Description: ");
                        fflush(stdin);
                        fgets(tempnewDescript,sizeof(tempnewDescript),stdin);
                        tempnewDescript[strlen(tempnewDescript)-1]='\0';
                        fflush(stdin);
                    }
                }
            }
            char tempPass[MAX_PASSL];
            system("CLS");
            printf("[Verification]\n");
            printf("Input your password: ");
            fflush(stdin);
            scanf("%s", tempPass);
            for(checker2=-1;checker2==-1;)
            {
                if(strcmp(tempPass,UserInfo[index].UserP)!=0)
                {
                    system("CLS");
                    printf("[Wrong Password! Try Again!]\n");
                    printf("Input your password: ");
                    scanf("%s", tempPass);
                }

                else
                {
                    fflush(stdin);
                    char finalchoice;
                    strcpy(UserInfo[index].Description,tempnewDescript);
                    createDescriptionfile(index,UserInfo);
                    UpdateDirectory(UserInfo);
                    system("CLS");
                    printf("[Description Updated Successfuly!]\n");
                    printf("Input any letter to continue: ");
                    scanf("%c", &finalchoice);
                    if(finalchoice=='n')
                    {
                        printf("Congratulations you found an easter egg!");
                    }
                    checker2=1;
                }
            }
            break;
        case 3:
            nchecker=1;
            break;
        
        default:
            break;
        }
    }
}

/* personalConnections let's the user add and view their current connections
 @param index - index of the user
 @param UserInfo - Used to show the connections and potential connections while also being used to create and update files.
 Pre-condition: the user may only input 1, 2, or 5 as the others aren't available
*/

void personalConnections(int index, struct UserInfo UserInfo[]) //
{
    int nChecker=-1, nInput;

    for(;nChecker==-1;)
    {
        system("CLS");
        printf("[Personal Connections]\n");
        printf("[1] Add New Connection\n[2] View Personal Connections\n[3] Remove Personal Connection\n[4] View User Connections\n[5] Return to Menu\n");
        printf("Input your choice: ");
        fflush(stdin);
        scanf("%d", &nInput);

        switch (nInput)
        {
        case 1:
            int ChosenIndex, i, j, Checker=-1, CurrentUsers=lineCounter();
            char Input[MAX_USERL];
            system("CLS");
            printf("[View All Users]\n");
            for(i=1; i<CurrentUsers;i++)
            {
                if(strcmp(UserInfo[index].UserN,UserInfo[i].UserN)!=0)
                {
                    printf("[User Number %d] %s\n", i, UserInfo[i].UserN);
                }
            }
            printf("-End of List-\n");
            printf("Input username to add: ");

            scanf("%s", Input);
            for(;Checker==-1;)
            {
                for(j=1; j<CurrentUsers&&Checker==-1; j++)
                {
                    if(strcmp(Input,UserInfo[j].UserN)==0)
                    {
                        ChosenIndex=j;
                        Checker=1;
                        createConnectionsfile(index,UserInfo,ChosenIndex);
                        inputConnections(UserInfo);
                    }
                }

                if(Checker==-1)
                {
                    system("CLS");
                    printf("[Invalid User! Try Again!]\n");
                    printf("Input username to add: ");
                    scanf("%s", Input);
                }
            }
            char finalchoice;
            fflush(stdin);
            printf("User Successfully Added!\n");
            printf("Input any letter to continue: ");
            scanf("%c", &finalchoice);
            if(finalchoice=='d')
            {
                printf("Congratulations you found an easter egg!");
            }

            break;
        case 2:
            fflush(stdin);
            inputConnections(UserInfo);
            char filename[100];
            strcpy(filename,UserInfo[index].UserN);
            strcat(filename,"-PConnections.txt");
            int x, linecounters=connectionLineCounter(filename);
            system("CLS");
            printf("[View Connections]\n");
            for(x=0; x<linecounters; x++)
            {
                printf("%s\n", UserInfo[index].PersonalConnections[x]);
            }
            char finalchoiced;
            printf("-End of List-\n");
            printf("Input any key to exit: ");
            scanf("%c", &finalchoiced);
            if(finalchoiced=='r')
            {
                printf("Congratulations you found an easter egg!");
            }

            break;
        case 3:
            /* code */
            break;
        case 4:
            /* code */
            break;
        case 5:
            nChecker=1;
            break;
        default:
            break;
        }
    }
}

/* UserModule is the user's main menu as it asks the user what he wishes to do with gummiphone
 @param index - index of the user
 @param UserInfo - array of structs used for verification, viewing, editing, and input.
 Pre-condition: may input anything but 4 since it's still under development
*/
void UserModule(int index, struct UserInfo UserInfo[])
{
    char cWelc;
    int i, nLogOut=-1;
    system("CLS");
    printf("[Log In Success!]\n");
    printf("Welcome %s\n", UserInfo[index].UserN);
    printf("Please Input Y to continue: ");
    fflush(stdin);
    scanf("%c", &cWelc);
    fflush(stdin);
    if(cWelc=='Y'||cWelc=='y')
    {
        for(i=0;nLogOut==-1;i++)
        {
            int nInput, nChecker=0;
            for(;nChecker!=-1;)
            {
                system("CLS"); // doesn't work in cmd fix this along with the color
                printf("[%s's Module]\n", UserInfo[index].UserN);
                printf("[1] Compose Message\n[2] Inbox\n[3] Sent Messages\n[4] View Announcements\n[5] Modify Personal Contents\n[6] Modify Account Security\n[7] Modify Personal Connections\n[8] Browse Users\n[9] Log Out\n");
                printf("Enter your choice: ");

                scanf("%d", &nInput);
                fflush(stdin);
                if (nInput>0&&nInput<10)
                nChecker=-1;
                else
                printf("Invalid Input!");
            }

            switch (nInput)
            {
            case 1:
                composePMessage(index,UserInfo);
                break;
            case 2:
                viewInbox(index,UserInfo);
                break;
            case 3:
                sentMessages(index,UserInfo);
                break;
            case 4:
                /* code */
                break;
            case 5:
                modifyPContents(index,UserInfo);
                break;
            case 6:
                modifyASecurity(index,UserInfo);
                break;
            case 7:
                personalConnections(index,UserInfo);
                break;
            case 8:
                viewUsers(index,UserInfo);
                break;
            case 9:
                nLogOut=1;
                break;
            
            default:
                break;
            }
        }
    }
    system("CLS");
    printf("[Logged Out. Thank you for using Gummiphone!]");
}




int main()
{
    int nInput;
	struct UserInfo UserInfo[MAX_SIZE];
    inputValue(UserInfo);
    inputUserDescription(UserInfo);
    inputConnections(UserInfo);
    printMainPage(&nInput);
    

    switch (nInput)
    {
    case 1:
        createAccount(UserInfo);
        break;

    case 2:
        UserModule(logIn(UserInfo),UserInfo);
        break;
    
    default:
        printf("In Development!");
        break;
    }

   return 0;
}