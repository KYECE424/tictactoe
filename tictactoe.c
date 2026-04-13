#include <stdio.h>


/* Uniform Rules:
 * Error of any kind: return -1
 * Success return: 1
 * Specific Error by function: below -1
 */


int super_board[3][3];

int set_board(int x) {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3;j++) {
      super_board[i][j] = x;
    }
  }
  return 1;
}

int initialize_board() {
  if (set_board(0) != 1) {
    return -1;
  }
  return 1;
}

int set_specific_block(int x, int y, int val) {
  super_board[x][y] = val;
  return 1;
}

int place_block(int x, int y, int val) {
  if (super_board[x][y] != 0) {
    return -1;
  }
  set_specific_block(x,y,val);
  return 1;
}


int check_win() {

  int top_left = super_board[0][0];
  int top_middle = super_board[0][1];
  int top_right = super_board[0][2];

  int middle_left = super_board[1][0];
  int middle_middle = super_board[1][1];
  int middle_right = super_board[1][2];

  int bottom_left = super_board[2][0];
  int bottom_middle = super_board[2][1];
  int bottom_right = super_board[2][2];

  /* Case 1: Vertically conencted */
  if (top_left == middle_left && middle_left == bottom_left) {
    return top_left;
  }
  if (top_right == middle_right && middle_right == bottom_right) {
    return top_right;
  }
  if (top_middle == middle_middle && middle_middle == bottom_middle) {
    return top_middle;
  }

  /* Case 2: Horizontally connected */
  if (top_left == top_middle && top_middle == top_right) {
    return top_left;
  }
  if (middle_left == middle_middle && middle_middle == middle_right) {
    return middle_left;
  }
  if (bottom_left == bottom_middle && bottom_middle == bottom_right) {
    return bottom_left;
  }

  /* Case 3: Cross connection */
  if (top_left == middle_middle && middle_middle == bottom_right) {
    return top_left;
  }
  if (top_right == middle_middle && middle_middle == bottom_left) {
    return top_right;
  }

  /* Case 4: Draw */
  int draw = 1;
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      if (super_board[i][j] == 0) {
        //printf("SUPER DRAW NULLIFIED\n");
        draw == 0;
        return 0;
      }
    }
  }
  if (draw == 1) {
    return 3;
  }

  /* Case 5: Empty */
  return 0;

}

int print_board() {
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      printf("%d " , super_board[i][j]);
    }
    printf("\n");
  }
  return 1;
}


int main() {
  printf("Welcome to tictactoe game! \n");
  int cont = 1;
  while (cont == 1) {
    /* ==============================================================ONE MATCH=========================================*/
    initialize_board();
    print_board();
    int p1_x = -1;
    int p1_y = -1;
    int p2_x = -1;
    int p2_y = -1;

    int state = 0;
    while (state == 0) {
      printf("===================================================\n");
      printf("Enter Player 1 X coordinate\n");
      scanf("%d",&p1_x);
      printf("Enter Player 1 Y coordinate\n");
      scanf("%d",&p1_y);
      printf("===================================================\n");
      place_block(p1_x , p1_y , 1);
      print_board();
      //printf("CHECKPOINT 1\n");
      state = check_win();

      if (state != 0) {
        break;
      }

      printf("===================================================\n");
      printf("Enter Player 2 X coordinate\n");
      scanf("%d",&p2_x);
      printf("Enter Player 2 Y coordinate\n");
      scanf("%d",&p2_y);
      printf("===================================================\n");
      place_block(p2_x , p2_y , 2);
      print_board();
      //printf("CHECKPOINT 2\n");
      state = check_win();
    }
    printf("===================== RESULT ======================\n");
    if (state == 1) {
      printf("Player 1 won\n");
    } else if (state == 2) {
      printf("Player 2 won\n");
    } else if (state == 3) {
      printf("Draw\n");
    }
    printf("===================== RESULT ======================\n");
    /* ==============================================================ONE MATCH=========================================*/
    printf("Continue? (1 for yes, 2 for no)\n");
    scanf("%d",&cont_result);
    int cont_result = -1;
    if (cont_result == 1) {
      cont == 1;
    } else if (cont_result == 2) {
      cont = 2;
      break;
    }
  }

  return 0;

}
