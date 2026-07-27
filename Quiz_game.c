#include<stdio.h>
#include<ctype.h>  // to include toupper function

typedef struct {
    const char *question;
    const char *options[3];
    char answer;
} Question;

int main(){

    Question quiz[] = {
        {
            "Which language is mainly used for system programming?",
            {"A. Python", "B. C", "C. Java"},
            'B'
        },
        {
            "What does CPU stand for?",
            {"A. Central Processing Unit", "B. Computer Personal Unit", "C. Central Processor Unit"},
            'A'
        },
        {
            "Who invented the light bulb?",
            {"A. Nikola Tesla", "B. Thomas Edison", "C. Alexander Graham Bell"},
            'B'
        },
        {
            "Which header file is needed to use printf() in C?",
            {"A. stdio.h", "B. conio.h", "C. string.h"},
            'A'
        },
        {
            "Which of these is an operating system?",
            {"A. Microsoft Windows", "B. Google Chrome", "C. Intel Processor"},
            'A'
        }
    };

    int questioncount = sizeof(quiz) / sizeof(quiz[0]);

    char guess = '\0';
    int score = 0;

    printf("--------QUIZ GAME--------\n");

    for(int i = 0;i<questioncount;i++){

        printf("\n%s\n", quiz[i].question);
        for (int j = 0; j < 3; j++) {
            printf("%s\n", quiz[i].options[j]);
        }

        printf("What is your choice: ");
        scanf(" %c", &guess);
        guess = toupper(guess);
        
        if(guess == quiz[i].answer){
            printf("Correct\n");
            score++;
        }
        else{
            printf("Wrong answer\n");
        }

    }

    float percentage = ((float)score / questioncount) * 100;
    printf("Your score is %d out of %d points\n",score,questioncount);
    printf("You scored %.2f%%\n", percentage);
    

    return 0;
}