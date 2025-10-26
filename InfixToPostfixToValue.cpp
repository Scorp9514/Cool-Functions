#include <iostream>
#include <cstdlib>
using namespace std;

typedef struct s{
    int item[100];
    int top = -1;
}stack;

stack S;


// 判斷字元為哪種符號
int inputType(char ch){
    if ((ch == '+') || (ch == '-') || (ch == '*') || (ch == '/') || (ch == '%'))
    return 0;
    else if ((ch == '(') || (ch == '[') || (ch == '{'))
    return 1;
    else if ((ch == ')') || (ch == '}') || (ch == ']'))
    return 2;
    else
    return 4; /* 字元為數字 */
}

int order(char ch){
    switch (ch)
    {
        case '{': return 1;
        case '[': return 2;
        case '(': return 3;

        case '+': return 4;
        case '-': return 4;

        case '*': return 5;
        case '/': return 5;
        case '%': return 5;
        default : return -100;
    }
}


// 中序運算式轉後序
void Infix2Postfix(char *infix, char *output)
{
    int i = 0;
    int j = 0;
    char ch;

    while ((ch = infix[i]) != '\0')
    {
        /* 字元為運算符 比較優先度看要不要pop stack 之後放到stack*/
        if (inputType(ch) == 0){

            // stack裡面沒東西就跳過while 直接把ch放到stack
            while(S.top >= 0 && order(ch) <= order(S.item[S.top])){
                output[j++] = S.item[S.top--];
                output[j++] = ' ';
            }
            S.item[++S.top] = ch;
            i++;
        }

        /* 字元為左括號就把括號放到Stack */
        else if (inputType(ch) == 1){
            S.item[++S.top] = ch;
            i++;
        }

        /* 字元為右括號 pop stack直到遇到對應的左括號 再把左括號也pop掉 */
        else if (inputType(ch) == 2){
            
            // 判斷字元是哪種右括號
            char gua_hao;
            switch (ch){
                case ')': gua_hao = '('; break;
                case ']': gua_hao = '['; break;
                case '}': gua_hao = '{'; break;
            }

            // stack的頂端不是對應的左括號就pop到output
            while (S.top >=0 && S.item[S.top] != gua_hao){
                output[j++] = S.item[S.top--];
                output[j++] = ' ';
            }

            // 把左括號pop掉
            S.top--;
            i++;
        }


        /* 字元為數字 取數字出來放到output 直到遇到非數字的字元 */
        else if (inputType(ch) == 4){
            while (infix[i] != '\0' && inputType(infix[i]) == 4){
                output[j++] = infix[i++];
            }
            output[j++] = ' ';
        }
    }

    // 剩下的全部pop光
    while (S.top > -1)
	{
		output[j++] = S.item[S.top--];
        output[j++] = ' ';
    }

    // 把output最後一位設為'\0'方便輸出
    output[j] = '\0';
    return;
}

// 後序運算式算值 遇到運算符就把兩個數字從stack拿出來運算

stack S2;
int PostfixValue(char *postfix)
{
    // postfix的index
    int i = 0;
    int num1 = -1;
    int num2 = -1;

    while(postfix[i]!= '\0'){
        // 是數字就取出整個數字放到S2
        if (isdigit(postfix[i])){
            char num[20];
            int charI = 0;
            while (postfix[i]!='\0' && isdigit(postfix[i])){
                num[charI++] = postfix[i++];
            }
            num[charI] = '\0';

            //把原本是char的num轉成int後放到S2
            S2.item[++S2.top] = atoi(num);
        }
        else if(postfix[i] == ' '){
            i++; //跳過空格
            continue;
        }
        // 如果postfix[i]不是數字 -> 運算符, 取出stack最上面兩個數字做運算後放到stack
        else{
            // num1, 最上面的數字
            num1 = S2.item[S2.top--];
            // num2, 第二上面的數字
            num2 = S2.item[S2.top--];

            if (postfix[i] == '+'){
                S2.item[++S2.top] = num2 + num1;
            }
            else if (postfix[i] == '-'){
                S2.item[++S2.top] = num2 - num1;
            }
            else if (postfix[i] == '*'){
                S2.item[++S2.top] = num2 * num1;
            }
            else if (postfix[i] == '/'){
                S2.item[++S2.top] = num2 / num1;
            }
            else if (postfix[i] == '%'){
                S2.item[++S2.top] = num2 % num1;
            }
        }
        
        i++;
    }
    
    // stack裡面最上面的數字即為答案
    return S2.item[S2.top];
}
int main()
{
    char infix[100];
    char postfix[100];

    // 由使用者輸入中序表示式
    cout << "此為一個中序轉後序的程式，請輸入中序運算式：" << endl;
    cin.getline(infix,sizeof(infix));

    // Infix to postfix 轉換
    Infix2Postfix(infix, postfix);
    cout << endl << "轉換後的後序運算式為：" << endl;

    // postfix不是'\0'就繼續輸出
    for (int i=0; postfix[i] != '\0'; i++)
    {
        cout << postfix[i];
    }
        
    
    // Postfix 算值
    int calResult = PostfixValue(postfix);
    cout << endl << "後序運算式的值為：" << endl;
    cout << calResult << endl;
}