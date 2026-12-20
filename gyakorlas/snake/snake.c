#include <stdio.h>
#include <time.h>
#include <stdlib.h>

#define HEIGHT 10
#define WIDTH 20

void init_field(char field[HEIGHT][WIDTH], int apple_num){
    int row_apples = 0; 
    
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            if(apple_num != 0 && row_apples < 2){
                int random = rand() % 2;
                if(random == 1){
                    field[i][j] = 'a';
                    apple_num--;
                    row_apples++;
                }else{
                    field[i][j] = ' ';
                }
            }else{
                field[i][j] = ' ';
            }

        }
        row_apples = 0;
        
    }

}

void init_snake(int snake[9][2]){
    snake[0][0] = 0;
    snake[0][1] = 0;
    for (int i = 1; i < 9; i++){
        snake[i][0] = i;
        snake[i][1] = 0;
    }

    for (int i = 0; i < 9; i++)
    {
        printf("X:%d Y:%d\n", snake[i][0], snake[i][1]);
    }
    
    
}

void print_game(char field[HEIGHT][WIDTH], int snake[9][2]){
    char work_matrix[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++)
    {
        for (int j = 0; j < WIDTH; j++)
        {
            work_matrix[i][j] = field[i][j];
        }
        
    }

    for (int i = 0; i < 9; i++)
    {
        if(i==0){
            work_matrix[snake[i][0]][snake[i][1]] = '8'; 
        }else{
            work_matrix[snake[i][0]][snake[i][1]] = '0';
        }
    }

    for (int i = 0; i < WIDTH; i++)
    {
        printf("-");
    }
    printf("\n");
    
    for (int i = 0; i < HEIGHT; i++)
    {
        printf("|");
        for (int j = 0; j < WIDTH; j++)
        {
            printf("%c", work_matrix[i][j]);
        }
        printf("|\n");
        
    }

    for (int i = 0; i < WIDTH; i++)
    {
        printf("-");
    }
    printf("\n");

    
}

int update_snake(char field[HEIGHT][WIDTH], int snake[9][2], char move){
    
    int new_head[2] = {snake[0][0], snake[0][1]};
    
    if(move == 'a'){
        new_head[1] -= 1;
        
    }else if(move == 'd'){
        new_head[1] += 1;
    }else if(move == 's'){
        new_head[0] += 1;
    }else if(move == 'w'){
        new_head[0] -= 1;
    }

    

    if(new_head[0] < 0 || new_head[0] >= HEIGHT ||
       new_head[1] < 0 || new_head[1] >= WIDTH){
        return -1;
    }

    int collected_apple = field[new_head[0]][new_head[1]] == 'a';

    int new_snake[9][2];
    new_snake[0][0] = new_head[0];
    new_snake[0][1] = new_head[1];
    for (int i = 1; i < 9; i++)
    {
        new_snake[i][0] = snake[i-1][0];
        new_snake[i][1] = snake[i-1][1];
    }
    

    for (int i = 1; i < 9; i++)
    {
        if(new_snake[i][0] == new_head[0] && new_snake[i][1] == new_head[1]){
            return -2;
        }
    }

    for (int i = 0; i < 9; i++) {
        snake[i][0] = new_snake[i][0];
        snake[i][1] = new_snake[i][1];
    }

    if (collected_apple) {
        field[new_head[0]][new_head[1]] = ' ';
        return 1;
    }

    return 0;
}

int main(void){

    srand(time(NULL));

    int apple_num = 10;

    char field[HEIGHT][WIDTH];
    int snake[9][2];

    init_field(field, apple_num);
    init_snake(snake);
    print_game(field, snake);

    int ch;

    
    while ((ch = getchar()) != EOF){
        if (ch == '\n') {
            continue;
        }
        if (ch != 'w' && ch != 'a' && ch != 's' && ch != 'd') {
            continue;
        }

        int result = update_snake(field, snake, (char)ch);
        if (result < 0) {
            printf("Jatek vege\n");
            break;
        }

        print_game(field, snake);
        if(result == 1){
            apple_num--;
        }

        if(apple_num == 0){
            printf("Minden almat begyujtotted!\n");
            break;
        }
    }

    return 0;
}
