import java.util.Scanner;
import java.util.Arrays;

public class Main {

  static int cnt(char[][] board,int x,int y)
  {
    int cnt_res = 0;
    int cnt_white = 0;
    int cnt_black = 0;

    for(int i=x;i<x+8;i++)
    {
      for(int j=y;j<y+8;j++)
      {
        if((i+j)%2==0)
        {
          if(board[i][j]=='W')
          {
            cnt_black++;
          }
          else
          {
            cnt_white++;      
          }
        }
        else
        {
          if(board[i][j]=='W')
          {
            cnt_white++;
          }
          else
          {
            cnt_black++;
          }
        }
      }
    }
    cnt_res = (cnt_black<=cnt_white) ? cnt_black : cnt_white;
    return cnt_res;
  }

  public static void main(String[] args)
  {
    Scanner input = new Scanner(System.in);
    char[][] board_input;
    int M,N,res;
    int new_res = 0;

    M = input.nextInt();
    N = input.nextInt();
    board_input = new char[M][N];
    res =M*N;

    for(int m=0;m<M;m++)
    {
      board_input[m] = input.next().toCharArray();
    }
    for(int i=0;i<M-7;i++)
    {
      for(int j=0;j<N-7;j++)
      {
        new_res = cnt(board_input,i,j);
        res = (res>=new_res) ? new_res :res;
      }
    }

    System.out.println(res);
  }
}