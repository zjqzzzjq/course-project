#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<windows.h>
#include<conio.h>
#include<time.h>

// 获取控制台句柄 声明为全局变量，在main函数中初始化
HANDLE hConsole;

// 颜色定义 
#define MY_COLOR_DEFAULT 7      // 默认白色
#define MY_COLOR_TITLE 14       // 标题
#define MY_COLOR_MENU 10        // 菜单选项
#define MY_COLOR_PROMPT 11      // 提示信息
#define MY_COLOR_SUCCESS 12     // 成功信息 
#define MY_COLOR_ERROR 13       // 错误信息
#define MY_COLOR_INFO 9         // 普通信息
#define MY_COLOR_WARNING 14     // 警告信息

#define maxuser 100
#define maxname 50
#define maxpassword 20
#define MAX_WINNERS 50
#define MAX_PROBLEMS 100
#define CODE_FILE_PATH "./"
typedef enum{
    ADMIN,
    COACH,
    NORMAL_USER
}UserType;
//用户类型 共三种

//竞赛试题结构体
typedef struct{
	int id;
	char title[100];
	char description[1000];
    char data_range[500];
    char sample_input[200];
    char sample_output[200];
    char difficulty[20];
    char algorithm[100];
    char solution_description[200];
    char answer_file[50];
}Problem; 

// 历届获奖信息结构体
typedef struct{
    char year[20];          
    char location[50];      
    char university[50];   
    char country[20];       
    char team[100];         
    char coach[50];         
}Winner;

// 结构体记录用户已AC的题目
#define MAX_SOLVED_PROBLEMS 100
struct User{
    char username[maxname]; 
    char password[maxpassword];
    UserType type;//用户类型
    int solved_problems;//AC题目数
    int total_submissions;//提交次数
    int score;//分数
    int solved_problem_ids[MAX_SOLVED_PROBLEMS]; // 已AC的题目ID数组
    int solved_count; // 已AC题目的数量
};

//用户数组
struct User users[maxuser];
int user_count=0;
int logged_in_index=-1; //-1表示未登录
int code_verified=0;//0验证码没通过，1验证码通过 不再改变

// 历届获奖数组
Winner winners[MAX_WINNERS];
int winner_count=0;

// 竞赛试题数组
Problem problems[MAX_PROBLEMS];
int problem_count=0;

//用户管理函数 
void clear();
void welcome();
void get_password(char *password);
void login();
void register_user();
void modify_password();
void delete_user();
void main_menu();
void user_menu();
void saveusers();
void loadusers();
void adminmenu();
void coachmenu();
void normalusermenu(); 

//ACM竞赛简介 
void read_comp_intro();
void read_comp_rule();
void comp_intro_menu();
void read_rating_standard();
void read_comp_structure();
void load_winners();
void display_winners();
void search_winners();
int generate_code();
int verify_code(); 

//ACM题库管理 
void init_problems();
void problem_menu();
void display_problem_list();
void display_problem_details(int id);
void search_problems();
void add_problem();
void delete_problem();
void check_and_create_directory(const char* path);
void scan_c_files();
void init_answer_files();
void generate_answer_file(int id);
void view_answer_file(int id);
void compile_and_run_answer(int id);


//ACM训练系统 
void competition_training();
void display_solution(int id);
void write_and_run_user_code(int problem_id);

//设置控制台输出颜色
void setColor(int color)
{
    SetConsoleTextAttribute(hConsole, color);
}

//函数部分
void clear()
{
    system("cls"); //系统调用cls  windows控制台句柄 
    setColor(MY_COLOR_DEFAULT); 
}

// 检查并创建目录
void check_and_create_directory(const char* path) {
    // 使用CreateDirectory函数创建目录
    if (!CreateDirectory(path, NULL) && GetLastError() != ERROR_ALREADY_EXISTS) {
        setColor(MY_COLOR_ERROR);
    printf("无法创建目录 %s！\n", path);
    printf("错误代码：%d\n", GetLastError());
    setColor(MY_COLOR_DEFAULT);
    }
}//检查并尝试创建指定路径的目录，仅在 “创建失败且并非目录已存在” 时输出错误信息，在 Windows 平台安全创建目录。

// 扫描curriculum design文件夹中的.c文件，并与试题ID对应
void scan_c_files() {
    WIN32_FIND_DATA findFileData;//windowsAPI类结构体 保存返回文件属性 
    HANDLE hFind = INVALID_HANDLE_VALUE; 
    char searchPath[200];
    char fileName[50];
    int fileId;
    int i;
    
    // 构建搜索路径：CODE_FILE_PATH*.c  
    sprintf(searchPath, "%s*.c", CODE_FILE_PATH);  
    
    setColor(MY_COLOR_INFO);
    printf("正在扫描 %s 文件夹中的.c文件...\n", CODE_FILE_PATH);
    setColor(MY_COLOR_DEFAULT);
    
    // 开始查找文件
    hFind = FindFirstFile(searchPath, &findFileData);
    if (hFind == INVALID_HANDLE_VALUE) {
        setColor(MY_COLOR_WARNING);
        printf("未找到任何.c文件。\n");
        setColor(MY_COLOR_DEFAULT);
        return;
    }
    
    // 遍历所有找到的.c文件
    do {
        // 跳过目录
        if (!(findFileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
            // 提取文件名（不含路径和扩展名）
            strcpy(fileName, findFileData.cFileName);
            
            // 尝试将文件名转换为整数ID
            if (sscanf(fileName, "%d.c", &fileId) == 1) {
                // 查找对应的试题
                for (i = 0; i < problem_count; i++) {
                    if (problems[i].id == fileId) {
                        // 构建完整文件路径
                        char fullPath[200];
                        sprintf(fullPath, "%s%s", CODE_FILE_PATH, findFileData.cFileName);
                        
                        // 更新试题的answer_file字段
                        strcpy(problems[i].answer_file, fullPath);
                        setColor(MY_COLOR_SUCCESS);
                        printf("找到试题 %d 的标准答案文件：%s\n", fileId, fullPath);
                        setColor(MY_COLOR_DEFAULT);
                        break;
                    }
                }
            }
        }
    } while (FindNextFile(hFind, &findFileData) != 0);
    
    // 关闭查找句柄
    
    FindClose(hFind);
    setColor(MY_COLOR_SUCCESS);
    printf(".c文件扫描完成！\n");
    setColor(MY_COLOR_DEFAULT);
}

//获取密码，显示为*
void get_password(char *password) {
    int i = 0;
    char ch;
    
    while (1) {
        ch = getch();
        if (ch == '\r' || ch == '\n') {
            password[i] = '\0';
            printf("\n");
            break;
        } else if (ch == 8) { //退格键
            if (i > 0) {
                i--;
                printf("\b \b");
            }
        } else if (i < maxpassword - 1) {
            password[i++] = ch;
            printf("*");
        }
    }
}

void saveusers()
{
    int i, j;
    FILE *fp=fopen("user_information.txt", "w");
    if(fp==NULL)
    {
        setColor(MY_COLOR_ERROR);
    printf("用户文件信息保存失败！");
    setColor(MY_COLOR_DEFAULT);
        Sleep(1000);
        return;
    }
    for(i=0;i<user_count;i++)
    {
        fprintf(fp,"%s|%s|%d|%d|%d|%d|%d|", users[i].username, users[i].password, users[i].type, users[i].solved_problems, users[i].total_submissions, users[i].score, users[i].solved_count);
        
        for(j=0;j<users[i].solved_count;j++)
        {
            fprintf(fp,"%d", users[i].solved_problem_ids[j]);
            if(j < users[i].solved_count - 1)
            {
                fprintf(fp,",");
            }
        }
        fprintf(fp,"\n");
    }
    fclose(fp);
}

void loadusers()
{
    FILE *fp=fopen("user_information.txt", "r");
    if(fp==NULL)
    {
        user_count=0;
        return;
    }
    char line[256];
    user_count=0;
    while(fgets(line,sizeof(line),fp)!=NULL&&user_count<maxuser)
    {
        line[strcspn(line ,"\n")]='\0';
        char *fen=strtok(line,"|");
        if(fen==NULL) continue;
        strcpy(users[user_count].username,fen);
        fen=strtok(NULL,"|");
        if(fen==NULL) continue;
        strcpy(users[user_count].password,fen);
        fen=strtok(NULL,"|");
        if(fen==NULL) continue;
        users[user_count].type=atoi(fen);
        fen=strtok(NULL,"|");
        if(fen==NULL) continue;
        users[user_count].solved_problems=atoi(fen);
        fen=strtok(NULL,"|");
        if(fen==NULL) continue;
        users[user_count].total_submissions=atoi(fen);
        fen=strtok(NULL,"|");
        if(fen==NULL) continue;
        users[user_count].score=atoi(fen);
        
        // 加载已AC题目的数量
        fen=strtok(NULL,"|");
        if(fen==NULL) continue;
        users[user_count].solved_count=atoi(fen);
        
        // 加载已AC的题目ID列表
        fen=strtok(NULL,"|");
        if(fen!=NULL)
        {
            char *id_str = strtok(fen, ",");
            int j=0;
            while(id_str!=NULL && j<MAX_SOLVED_PROBLEMS)
            {
                users[user_count].solved_problem_ids[j] = atoi(id_str);
                id_str = strtok(NULL, ",");
                j++;
            }
        }
        else
        {
            users[user_count].solved_count=0;
        }
        
        user_count++;
    }
    fclose(fp);
    setColor(MY_COLOR_SUCCESS);
    printf("成功加载 %d 条用户记录！\n", user_count);
    setColor(MY_COLOR_DEFAULT);
    Sleep(1000);
}

void welcome()
{
    clear();
    
    setColor(MY_COLOR_TITLE);
    printf("  ############################################################################\n");
    Sleep(100);
    
    printf("  #                                                                          #\n");
    Sleep(100);
    
    printf("  #            AAAAAA             CCCCCCC        MMMMMMMM   MMMMMMMM         #\n");
    Sleep(150);
    printf("  #           AAA   AA           CCCCCCCCC      MM     MMM   MMM  MM         #\n");
    Sleep(150);
    printf("  #          AA     AA         CCC      CC     MM      MM   MM   MM          #\n");
    Sleep(150);
    printf("  #         AA      AAA      CCC              MM       MMMM      MM          #\n");
    Sleep(150);
    printf("  #       AAAAAAAAAAAAA     CCC               MM       MMMM      MM          #\n");
    Sleep(150);
    printf("  #      AAA        AAA    CC                MM        MMM       MM          #\n");
    Sleep(150);
    printf("  #     AAA         AAA    CCC               MM                  MM          #\n");
    Sleep(150);
    printf("  #    AAA           AAA    CCC      CC     MM                   MM          #\n");
    Sleep(150);
    printf("  #    AAA           AAA     CCCCCCCCC     MM                   MMM          #\n");
    Sleep(150);
    printf("  #   AAA            AAA     CCCCCCC    MMMMMMM                MMMMMM        #\n");
    Sleep(150);
    
    printf("  #                                                                          #\n");
    Sleep(100);

    printf("  #                       ACM竞赛管理与训练系统 v1.0                         #\n");
    Sleep(200);
    
    printf("  #                                                                          #\n");
    Sleep(100);
    
    printf("  #                    Welcome to ACM Management System                      #\n");
    Sleep(200);
    

    printf("  #                                                                          #\n");
    Sleep(100);
    printf("  #                                                                          #\n");
    Sleep(100);
    printf("  #                                                                          #\n");
    Sleep(100);
    
    printf("  ############################################################################\n");
    Sleep(100);
    
    setColor(MY_COLOR_PROMPT);
    printf("\n\n\t\t\t  按任意键继续   \n");
    setColor(MY_COLOR_DEFAULT);
    getch();
}

//用户登录功能
void login() {
    char username[maxname];
    char password[maxpassword];
    int i, found, trycount = 0; 
    
    while (1) {
        clear();
        setColor(MY_COLOR_TITLE);
        printf("========================================\n");
        printf("*              用户登录                *\n");
        printf("========================================\n");
        setColor(MY_COLOR_INFO);
        printf("输入 'exit' 可返回用户管理菜单\n");
        setColor(MY_COLOR_TITLE);
        printf("========================================\n");
        setColor(MY_COLOR_PROMPT);
        
        printf("请输入用户名：");
        setColor(MY_COLOR_DEFAULT);
        scanf("%s", username);
        
        // 检查是否要退出登录
        if (strcmp(username, "exit") == 0) {
            setColor(MY_COLOR_INFO);
            printf("返回用户菜单...\n");
            Sleep(500);
            setColor(MY_COLOR_DEFAULT);
            return;
        }
        
        setColor(MY_COLOR_PROMPT);
        printf("请输入密码：");
        setColor(MY_COLOR_DEFAULT);
        get_password(password);
        
        found = 0;
        for (i = 0; i < user_count; i++) { 
            if (strcmp(users[i].username, username) == 0) {
                found = 1;
                if (strcmp(users[i].password, password) == 0) {
                    setColor(MY_COLOR_SUCCESS);
                    printf("登录成功！\n");
                    printf("欢迎您，%s！\n", username);
                    logged_in_index = i;
                    Sleep(1000);
                    setColor(MY_COLOR_DEFAULT);
                    switch(users[i].type){
                        case ADMIN:
                            adminmenu();
                            break;
                        case COACH:
                            coachmenu();
                            break;
                        case NORMAL_USER:
                            normalusermenu();
                            break;
                    } 
                    return;
                } else {
                    trycount++;
                    setColor(MY_COLOR_ERROR);
                    printf("密码错误！您还有 %d 次尝试机会 \n", 5 - trycount);
                    setColor(MY_COLOR_PROMPT);
                    printf("按任意键重新输入   \n");
                    while(getchar()!='\n');
                    getch();
                    setColor(MY_COLOR_DEFAULT);
                    break;
                }
            }
        }
        
        if (!found) {
            setColor(MY_COLOR_ERROR);
            printf("用户名不存在！\n");
            setColor(MY_COLOR_PROMPT);
            printf("按任意键重新输入...\n");
            setColor(MY_COLOR_DEFAULT);
            while (getchar() != '\n');
            getch(); // 清除缓冲区
        }
        
        // 检查登录尝试次数
        if (trycount >= 5) {
            setColor(MY_COLOR_WARNING);
            printf("\n密码连续5次输入错误，请等待30s后再试...\n");
            for (i = 30; i > 0; i--) { 
                printf("\r%ds", i);
                Sleep(1000);
            }
            printf("\n");
            setColor(MY_COLOR_PROMPT);
            printf("按任意键继续...\n");
            getch(); 
            setColor(MY_COLOR_DEFAULT);
            trycount = 0;
        }
    }
}

//用户注册功能
void register_user() {
    char username[maxname];
    char password[maxpassword];
    int i, found; 
    int usertype;
    clear();
    setColor(MY_COLOR_TITLE);
    printf("========================================\n");
    printf("*              用户注册                *\n");
    printf("========================================\n");
    setColor(MY_COLOR_DEFAULT);
    
    if (user_count >= maxuser) {
        setColor(MY_COLOR_ERROR);
        printf("用户数量已达上限，无法注册新用户！\n");
        setColor(MY_COLOR_DEFAULT);
        getch();
        return;
    }
    
    setColor(MY_COLOR_PROMPT);
    printf("请输入用户名：");
    setColor(MY_COLOR_DEFAULT);
    scanf("%s", username);
    
    // 检查用户名是否已存在
    found = 0;
    for (i = 0; i < user_count; i++)
    { 
        if (strcmp(users[i].username, username) == 0) {
            found = 1;
            break;
        }
    }
    
    if (found) {
        setColor(MY_COLOR_ERROR);
        printf("%s 用户已存在，无法注册\n", username);
        setColor(MY_COLOR_DEFAULT);
        getch();
        return;
    }
    
    setColor(MY_COLOR_PROMPT);
    printf("请输入密码：");
    setColor(MY_COLOR_DEFAULT);
    get_password(password);
    setColor(MY_COLOR_PROMPT);
    printf("请选择用户类型：\n");
    setColor(MY_COLOR_MENU);
    printf("1. 普通用户（默认）\n");
    printf("2. 教练\n");   
    printf("3. 管理员\n");
    setColor(MY_COLOR_PROMPT);
    printf("请输入对应数字选择用户类型：");
    setColor(MY_COLOR_DEFAULT);
    scanf("%d",&usertype);
    strcpy(users[user_count].username,username);
    strcpy(users[user_count].password,password);
    switch(usertype)
    {
        case 1:
        users[user_count].type=NORMAL_USER;
        break;
        case 2:
        users[user_count].type=COACH;
        break;
        case 3:
        users[user_count].type=ADMIN;
        break;
        default:
        users[user_count].type=NORMAL_USER;
    break;
    }
    users[user_count].solved_problems = 0;
    users[user_count].total_submissions = 0;
    users[user_count].score=0;
    users[user_count].solved_count=0;
    // 初始化已AC题目数组
    int j;
    for(j=0; j<MAX_SOLVED_PROBLEMS; j++)
    {
        users[user_count].solved_problem_ids[j] = 0;
    }
    user_count++;
    
    saveusers();
    setColor(MY_COLOR_SUCCESS);
    printf("注册成功！\n");
    setColor(MY_COLOR_DEFAULT);
    getch();
}

//密码修改功能
void modify_password() {
    char username[maxname];
    char old_password[maxpassword];
    char new_password[maxpassword];
    int i, found; 
    
    clear();
    setColor(MY_COLOR_TITLE);
    printf("========================================\n");
    printf("*             修改密码                *\n");
    printf("========================================\n");
    setColor(MY_COLOR_DEFAULT);
    
    setColor(MY_COLOR_PROMPT);
    printf("请输入用户名：");
    setColor(MY_COLOR_DEFAULT);
    scanf("%s", username);
    
    // 检查用户是否存在
    found = 0;
    for (i = 0; i < user_count; i++) { 
        if (strcmp(users[i].username, username) == 0) {
            found = 1;
            break;
        }
    }
    
    if (!found) {
        setColor(MY_COLOR_ERROR);
        printf("%s 用户不存在，无法修改密码\n", username);
        setColor(MY_COLOR_DEFAULT);
        getch();
        return;
    }
    
    setColor(MY_COLOR_PROMPT);
    printf("请输入原密码：");
    setColor(MY_COLOR_DEFAULT);
    get_password(old_password);
    
    if (strcmp(users[i].password, old_password) != 0) {
        setColor(MY_COLOR_ERROR);
        printf("原密码错误，无法修改密码！\n");
        setColor(MY_COLOR_DEFAULT);
        getch();
        return;
    }
    
    setColor(MY_COLOR_PROMPT);
    printf("请输入新密码：");
    setColor(MY_COLOR_DEFAULT);
    get_password(new_password);
   strcpy(users[i].password, new_password);
    saveusers();
    
    setColor(MY_COLOR_SUCCESS);
    printf("密码修改成功！\n");
    setColor(MY_COLOR_DEFAULT);
    getch();
    return;}

//用户删除功能
void delete_user() {
    char username[maxname];
    int i, j, found; 
    
    clear();
    setColor(MY_COLOR_TITLE);
    printf("========================================\n");
    printf("*             删除用户                *\n");
    printf("========================================\n");
    setColor(MY_COLOR_DEFAULT);
    
    setColor(MY_COLOR_PROMPT);
    printf("请输入要删除的用户名：");
    setColor(MY_COLOR_DEFAULT);
    scanf("%s", username);
    
    // 查找用户
    found = 0;
    for (i = 0; i < user_count; i++) { 
        if (strcmp(users[i].username, username) == 0) {
            found = 1;
            break;
        }
    }
    
    if (!found) {
        setColor(MY_COLOR_ERROR);
        printf("%s 用户不存在，无法删除用户\n", username);
        setColor(MY_COLOR_DEFAULT);
        getch();
        return;
    }
    
    // 删除用户
    for (j = i; j < user_count - 1; j++) { 
        users[j] = users[j + 1];
    }
    user_count--;
    
  saveusers();
    setColor(MY_COLOR_SUCCESS);
    printf("%s 用户删除成功\n", username);
    setColor(MY_COLOR_DEFAULT);
    getch();
    return;}

int generate_code()
{
    static int lastcode=0;
    int code;
    do{
        code=1000+rand()%9000;
    }
    while(code==lastcode);
    lastcode=code;
    return code;
}

int verify_code()
{
    int code=generate_code();
    char inputstr[20];
    int inputcode;
    
    clear();
    setColor(MY_COLOR_TITLE);
    printf("========================================\n");
    printf("*             验证码验证                *\n");
    printf("========================================\n");
    setColor(MY_COLOR_PROMPT);
    printf("输入 'exit' 可返回用户管理菜单\n"); // 提示用户退出方式
    setColor(MY_COLOR_INFO);
    printf("验证码：%d\n", code);
    setColor(MY_COLOR_PROMPT);
    printf("请输入验证码：");
    setColor(MY_COLOR_DEFAULT);
    scanf("%s", inputstr); // 读取字符串输入
    if(strcmp(inputstr,"exit")==0)
    {
        setColor(MY_COLOR_INFO);
        printf("返回用户管理菜单...\n");
        setColor(MY_COLOR_DEFAULT);
        Sleep(500);
        return -1;
    }
    inputcode=atoi(inputstr);//转化为整数
    if(inputcode==0&&strcmp(inputstr,"0")!=0)
    {
        setColor(MY_COLOR_ERROR);
        printf("输入无效，请输入数字或exit退出\n");
        setColor(MY_COLOR_DEFAULT);
        Sleep(1000);
        return 0;
    } 
    if(inputcode==code)
    {
        return 1;
    }
    else{
        setColor(MY_COLOR_ERROR);
        printf("验证码错误！");
        setColor(MY_COLOR_DEFAULT);
        Sleep(1000);
        return 0;
    }
}

// 初始化竞赛试题
void init_problems()
{
    if (problem_count > 0)
        return; // 已经初始化过

    // 题目1: A + B
    problems[problem_count].id = 1;
    strcpy(problems[problem_count].title, "A + B");
    strcpy(problems[problem_count].description, "输入两个整数，输出它们的和。");
    strcpy(problems[problem_count].data_range, "1 ≤ a, b ≤ 1000");
    strcpy(problems[problem_count].sample_input, "1 2");
    strcpy(problems[problem_count].sample_output, "3");
    strcpy(problems[problem_count].difficulty, "简单");
    strcpy(problems[problem_count].algorithm, "基础运算");
    strcpy(problems[problem_count].solution_description, "这是一道基础的算术题，主要考察C语言的基本输入输出和算术运算。\n\n解题思路：\n1. 读取两个整数a和b\n2. 计算它们的和sum = a + b\n3. 输出sum\n\n算法复杂度：\n- 时间复杂度：O(1)，只需要一次加法运算\n- 空间复杂度：O(1)，只需要存储两个整数\n\n代码实现：\n");
	//#include <stdio.h>\n\nint main() {\n    int a, b;\n    scanf(\"%d %d\", &a, &b);\n    printf(\"%d\\n\", a + b);\n    return 0;\n}");
    problem_count++;
    
    // 题目2: 01背包问题
    problems[problem_count].id = 2;
    strcpy(problems[problem_count].title, "01背包问题");
    strcpy(problems[problem_count].description, "有N件物品和一个容量为V的背包。第i件物品的重量是w[i]，价值是v[i]。求解将哪些物品装入背包可使这些物品的重量总和不超过背包容量，且价值总和最大。");
    strcpy(problems[problem_count].data_range, "1 ≤ N, V ≤ 1000; 1 ≤ w[i], v[i] ≤ 1000");
    strcpy(problems[problem_count].sample_input, "4 5\n2 12\n1 10\n3 20\n2 15");
    strcpy(problems[problem_count].sample_output, "37");
    strcpy(problems[problem_count].difficulty, "简单");
    strcpy(problems[problem_count].algorithm, "动态规划");
    strcpy(problems[problem_count].solution_description, "01背包问题是动态规划中的经典问题，每个物品只能选择放或不放。\n\n解题思路：\n1. 定义状态：dp[i][j] 表示前i个物品放入容量为j的背包的最大价值\n2. 状态转移方程：\n   dp[i][j] = max(dp[i-1][j], dp[i-1][j-w[i]] + v[i]) （如果j >= w[i]）\n   dp[i][j] = dp[i-1][j] （否则）\n3. 初始状态：dp[0][j] = 0，没有物品时价值为0\n\n算法优化：\n可以使用一维数组优化空间复杂度，将状态压缩为dp[j]，表示容量为j的背包的最大价值。\n状态转移方程变为：dp[j] = max(dp[j], dp[j-w[i]] + v[i])，注意需要从后往前遍历容量。\n\n算法复杂度：\n- 时间复杂度：O(N*V)\n- 空间复杂度：O(V)（优化后）\n\n代码实现：\n");
	//#include <stdio.h>\n#define MAX_N 1005\n#define MAX_V 1005\n\nint max(int a, int b) {\n    return a > b ? a : b;\n}\n\nint main() {\n    int N, V;\n    int w[MAX_N], v[MAX_N];\n    int dp[MAX_V] = {0};\n    \n    scanf(\"%d %d\", &N, &V);\n    for (int i = 1; i <= N; i++) {\n        scanf(\"%d %d\", &w[i], &v[i]);\n    }\n    \n    for (int i = 1; i <= N; i++) {\n        for (int j = V; j >= w[i]; j--) {\n            dp[j] = max(dp[j], dp[j - w[i]] + v[i]);\n        }\n    }\n    \n    printf(\"%d\\n\", dp[V]);\n    return 0;\n}");
    problem_count++;
    
    // 题目3: 完全背包问题
    problems[problem_count].id = 3;
    strcpy(problems[problem_count].title, "完全背包问题");
    strcpy(problems[problem_count].description, "有N种物品和一个容量为V的背包，每种物品都有无限件可用。第i种物品的重量是w[i]，价值是v[i]。求解将哪些物品装入背包可使这些物品的重量总和不超过背包容量，且价值总和最大。");
    strcpy(problems[problem_count].data_range, "1 ≤ N, V ≤ 1000; 1 ≤ w[i], v[i] ≤ 1000");
    strcpy(problems[problem_count].sample_input, "4 5\n2 12\n1 10\n3 20\n2 15");
    strcpy(problems[problem_count].sample_output, "40");
    strcpy(problems[problem_count].difficulty, "简单");
    strcpy(problems[problem_count].algorithm, "动态规划");
    strcpy(problems[problem_count].solution_description, "完全背包问题与01背包问题类似，但每种物品可以选择无限次。\n\n解题思路：\n1. 定义状态：dp[i][j] 表示前i个物品放入容量为j的背包的最大价值\n2. 状态转移方程：\n   dp[i][j] = max(dp[i-1][j], dp[i][j-w[i]] + v[i]) （如果j >= w[i]）\n   dp[i][j] = dp[i-1][j] （否则）\n3. 初始状态：dp[0][j] = 0，没有物品时价值为0\n\n算法优化：\n同样可以使用一维数组优化空间复杂度，与01背包不同的是，完全背包需要从前往后遍历容量。\n状态转移方程：dp[j] = max(dp[j], dp[j-w[i]] + v[i])\n\n算法复杂度：\n- 时间复杂度：O(N*V)\n- 空间复杂度：O(V)（优化后）\n\n代码实现：\n");
	//#include <stdio.h>\n#define MAX_N 1005\n#define MAX_V 1005\n\nint max(int a, int b) {\n    return a > b ? a : b;\n}\n\nint main() {\n    int N, V;\n    int w[MAX_N], v[MAX_N];\n    int dp[MAX_V] = {0};\n    \n    scanf(\"%d %d\", &N, &V);\n    for (int i = 1; i <= N; i++) {\n        scanf(\"%d %d\", &w[i], &v[i]);\n    }\n    \n    for (int i = 1; i <= N; i++) {\n        for (int j = w[i]; j <= V; j++) {\n            dp[j] = max(dp[j], dp[j - w[i]] + v[i]);\n        }\n    }\n    \n    printf(\"%d\\n\", dp[V]);\n    return 0;\n}");
    problem_count++;
     
    // 题目4: 多重背包问题 I
    problems[problem_count].id = 4;
    strcpy(problems[problem_count].title, "多重背包问题 I");
    strcpy(problems[problem_count].description, "有 N 件物品和一个容量是 V 的背包。每件物品只能使用一次。第 i 件物品的体积是 vi，价值是 wi。求解将哪些物品装入背包，可使这些物品的总体积不超过背包容量，且总价值最大。输出最大价值。");
    strcpy(problems[problem_count].data_range, "1 ≤ N ≤ 1000; 1 ≤ V ≤ 1000; 1 ≤ vi,wi ≤ 1000");
    strcpy(problems[problem_count].sample_input, "4 5\n1 2\n2 4\n3 4\n4 5\n");
    strcpy(problems[problem_count].sample_output, "8");
    strcpy(problems[problem_count].difficulty, "简单"); 
    strcpy(problems[problem_count].algorithm, "动态规划");
    strcpy(problems[problem_count].solution_description, "多重背包的核心是转化为 01 背包问题（最易理解的基础解法），也可以直接用二维 / 一维 DP 数组求解，以下先讲核心的一维 DP 解法。\n\n解题思路：\n1. 状态定义：定义 dp[j] 表示：容量为 j 的背包，能装入的最大价值\n2. 状态转移方程：对于每个物品 i（体积 w，价值 v，数量 n），遍历背包容量从 bag_weight 倒序到 w（和 01 背包一致，避免重复选），对每个容量 j；\n   可以选择选 k 个物品 i（k 不能超过物品总数，也不能超过当前容量能装的数量），取 \"不选\" 和 \"选 k 个\" 中的最大值\n3. 初始化：dp[0] = 0（容量为 0 的背包，价值为 0），其余 dp[j] = 0（初始无物品，价值为 0）\n4. 遍历顺序：先遍历物品（每个物品处理一次）；再遍历背包容量（从大到小，避免同一个物品被重复选多次）；最后遍历物品数量（对每个物品，尝试选 1~nums[i] 个）\n\n算法复杂度：\n- 时间复杂度：O(N*V*K)，其中 N 是物品数量，V 是背包容量，K 是每个物品的数量\n- 空间复杂度：O(V)（优化后）\n\n代码实现：\n");
	//#include <stdio.h>\n#define MAX_N 1005\n#define MAX_V 1005\n\nint max(int a, int b) {\n    return a > b ? a : b;\n}\n\nint main() {\n    int N, V;\n    int v[MAX_N], w[MAX_N], s[MAX_N];\n    int dp[MAX_V] = {0};\n    \n    scanf(\"%d %d\", &N, &V);\n    for (int i = 0; i < N; i++) {\n        scanf(\"%d %d %d\", &v[i], &w[i], &s[i]);\n    }\n    \n    for (int i = 0; i < N; i++) {\n        for (int j = V; j >= v[i]; j--) {\n            for (int k = 1; k <= s[i] && k * v[i] <= j; k++) {\n                dp[j] = max(dp[j], dp[j - k * v[i]] + k * w[i]);\n            }\n        }\n    }\n    \n    printf(\"%d\\n\", dp[V]);\n    return 0;\n}");
    problem_count++;
    // 题目5: 二分查找
    problems[problem_count].id = 6;
    strcpy(problems[problem_count].title, "二分查找");
    strcpy(problems[problem_count].description, "给定一个升序排列的数组和一个目标值，找出目标值在数组中的位置。如果目标值不存在于数组中，返回它将会被按顺序插入的位置。");
    strcpy(problems[problem_count].data_range, "1 ≤ N ≤ 10000; -10000 ≤ a[i], target ≤ 10000");
    strcpy(problems[problem_count].sample_input, "4\n1 3 5 6\n5");
    strcpy(problems[problem_count].sample_output, "2");
    strcpy(problems[problem_count].difficulty, "简单");
    strcpy(problems[problem_count].algorithm, "二分查找");
    strcpy(problems[problem_count].solution_description, "二分查找是一种在有序数组中查找目标值的高效算法。\n\n解题思路：\n1. 初始化左边界left=0，右边界right=n（数组长度）\n2. 当left < right时，计算中间位置mid = left + (right - left) / 2\n3. 如果nums[mid] < target，则目标值在右半部分，left = mid + 1\n4. 否则，目标值在左半部分或当前位置，right = mid\n5. 最终left的值就是目标值的位置或插入位置\n\n算法复杂度：\n- 时间复杂度：O(log n)\n- 空间复杂度：O(1)\n\n代码实现：\n");
	//#include <stdio.h>\n\nint searchInsert(int* nums, int numsSize, int target) {\n    int left = 0, right = numsSize;\n    while (left < right) {\n        int mid = left + (right - left) / 2;\n        if (nums[mid] < target) {\n            left = mid + 1;\n        } else {\n            right = mid;\n        }\n    }\n    return left;\n}\n\nint main() {\n    int n, target;\n    scanf(\"%d\", &n);\n    int nums[n];\n    for (int i = 0; i < n; i++) {\n        scanf(\"%d\", &nums[i]);\n    }\n    scanf(\"%d\", &target);\n    printf(\"%d\\n\", searchInsert(nums, n, target));\n    return 0;\n}");
    problem_count++;
    // 题目6: 找出数组中重复的数字
    problems[problem_count].id = 13;
    strcpy(problems[problem_count].title, "找出数组中重复的数字");
    strcpy(problems[problem_count].description, "在一个长度为 n 的数组 nums 里的所有数字都在 0 ～ n-1 的范围内。数组中某些数字是重复的，但不知道有几个数字重复了，也不知道每个数字重复了几次。请找出数组中任意一个重复的数字。");
    strcpy(problems[problem_count].data_range, "数组长度 n [1,100000]; 数组元素 nums[i] [0,n-1]");
    strcpy(problems[problem_count].sample_input, "nums = [2, 3, 5, 4, 3, 2, 6, 7]\n ");
    strcpy(problems[problem_count].sample_output, "2");
    strcpy(problems[problem_count].difficulty, "简单"); 
    strcpy(problems[problem_count].algorithm, "哈希表");
    strcpy(problems[problem_count].solution_description, "");
    problem_count++;
    
    // 题目7: 数值的整数次方
    problems[problem_count].id = 27;
    strcpy(problems[problem_count].title, "数值的整数次方");
    strcpy(problems[problem_count].description, "实现函数double Power(double base, int exponent)，求base的 exponent次方。");
    strcpy(problems[problem_count].data_range, "底数的绝对值不超过 10，指数的取值范围 [-2^31,2^31-1]。");
    strcpy(problems[problem_count].sample_input, "10 -2\n 100\n");
    strcpy(problems[problem_count].sample_output, "100");
    strcpy(problems[problem_count].difficulty, "中等");
    strcpy(problems[problem_count].algorithm, "快速幂");
    strcpy(problems[problem_count].solution_description, "数值的整数次方可以使用快速幂算法高效计算，特别是当指数很大时。\n\n解题思路：\n1. 处理特殊情况：底数为0且指数为负数时无效；指数为0时结果为1\n2. 处理负指数：将底数取倒数，指数取绝对值\n3. 使用快速幂算法计算正指数的幂：\n   - 将指数表示为二进制形式\n   - 例如，2^10 = 2^(8+2) = 2^8 * 2^2\n   - 遍历二进制位，当当前位为1时，将结果乘以当前底数的幂\n   - 每次迭代将底数的幂平方\n\n算法复杂度：\n- 时间复杂度：O(log n)，其中n是指数的绝对值\n- 空间复杂度：O(1)\n\n代码实现：\n");
	//#include <stdio.h>\n#include <math.h>\n\ndouble Power(double base, int exponent) {\n    if (base == 0 && exponent < 0) {\n        return 0; // 处理无效情况\n    }\n    \n    unsigned int abs_exponent;\n    if (exponent < 0) {\n        abs_exponent = (unsigned int)(-exponent);\n        base = 1.0 / base;\n    } else {\n        abs_exponent = (unsigned int)exponent;\n    }\n    \n    double result = 1.0;\n    while (abs_exponent) {\n        if (abs_exponent & 1) {\n            result *= base;\n        }\n        base *= base;\n        abs_exponent >>= 1;\n    }\n    \n    return result;\n}\n\nint main() {\n    double base;\n    int exponent;\n    scanf(\"%lf %d\", &base, &exponent);\n    printf(\"%lf\\n\", Power(base, exponent));\n    return 0;\n}");
    problem_count++;
    
    // 题目8: 反转链表
    problems[problem_count].id = 35;
    strcpy(problems[problem_count].title, "反转链表");
    strcpy(problems[problem_count].description, "反转一个单链表。");
    strcpy(problems[problem_count].data_range, "链表长度 [0,30]");
    strcpy(problems[problem_count].sample_input, "head = [1,2,3,4,5]\n ");
    strcpy(problems[problem_count].sample_output, "head = [5,4,3,2,1]");
    strcpy(problems[problem_count].difficulty, "简单"); 
    strcpy(problems[problem_count].algorithm, "迭代");
    strcpy(problems[problem_count].solution_description, "");
    problem_count++;

    // 题目9: 字符流中第一个只出现一次的字符
    problems[problem_count].id = 64;
    strcpy(problems[problem_count].title, "字符流中第一个只出现一次的字符");
    strcpy(problems[problem_count].description, "请实现一个函数用来找出字符流中第一个只出现一次的字符。");
    strcpy(problems[problem_count].data_range, "字符流读入字符数量 [0,1000]");
    strcpy(problems[problem_count].sample_input, "google\n ");
    strcpy(problems[problem_count].sample_output, "ggg#ll");
    strcpy(problems[problem_count].difficulty, "困难");
    strcpy(problems[problem_count].algorithm, "哈希表");
    strcpy(problems[problem_count].solution_description, "本题需要实时处理字符流，并找出第一个只出现一次的字符。\n\n解题思路：\n1. 使用一个数组或哈希表记录每个字符出现的次数\n2. 同时维护一个队列或索引数组记录字符出现的顺序\n3. 当插入新字符时，更新出现次数，并检查队列头部的字符是否出现超过一次，若超过则弹出\n4. 第一个只出现一次的字符就是队列头部的字符\n\n算法优化：\n可以使用一个大小为256的数组（ASCII字符集）记录字符出现的状态：\n- 0：未出现\n- -1：出现多次\n- 其他值：第一次出现的索引\n\n算法复杂度：\n- 时间复杂度：O(n)，每个字符最多被处理两次\n- 空间复杂度：O(1)，只需要固定大小的数组\n\n代码实现：\n");
	//#include <stdio.h>\n#include <string.h>\n#define MAX_CHAR 256\n\nint main() {\n    char str[MAX_CHAR];\n    int count[MAX_CHAR] = {0};\n    int first = 0;\n    \n    scanf(\"%s\", str);\n    \n    for (int i = 0; str[i] != '\\0'; i++) {\n        count[str[i]]++;\n        // 找到第一个只出现一次的字符\n        while (first <= i && count[str[first]] > 1) {\n            first++;\n        }\n        if (first > i) {\n            printf(\"#\");\n        } else {\n            printf(\"%c\", str[first]);\n        }\n    }\n    printf(\"\\n\");\n    return 0;\n}");
    problem_count++;
}

// 显示试题列表
void display_problem_list()
{
    clear();
    int i;
    setColor(MY_COLOR_TITLE);
    printf("======================================= 竞赛试题列表 =======================================\n");
    setColor(MY_COLOR_INFO);
    printf("%-6s %-40s %-15s %-20s\n", "编号", "标题", "难度", "算法点");
    setColor(MY_COLOR_TITLE);
    printf("----------------------------------------------------------------------------------------------\n");
    setColor(MY_COLOR_DEFAULT);

    for (i = 0; i < problem_count; i++)
    {
        printf("%-6d %-40s %-15s %-20s\n",
               problems[i].id,
               problems[i].title,
               problems[i].difficulty,
               problems[i].algorithm);
    }

    printf("----------------------------------------------------------------------------------------------\n");
    printf("共显示 %d 道试题\n", problem_count);
    printf("==============================================================================================\n");
    printf("按任意键返回...\n");
    getch();
}

// 显示试题详情
void display_problem_details(int id)
{
    clear();
    int i, found = 0;
    for (i = 0; i < problem_count; i++)
    {
        if (problems[i].id == id)
        {
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("未找到编号为 %d 的试题！\n", id);
        printf("按任意键返回...\n");
        getch();
        return;
    }

    printf("======================================= 试题详情 =======================================\n");
    printf("编号：%d\n", problems[i].id);
    printf("标题：%s\n", problems[i].title);
    printf("难度：%s\n", problems[i].difficulty);
    printf("算法点：%s\n", problems[i].algorithm);
    printf("==============================================================================================\n");
    printf("题干：\n%s\n", problems[i].description);
    printf("==============================================================================================\n");
    printf("数据范围：\n%s\n", problems[i].data_range);
    printf("==============================================================================================\n");
    printf("样例输入：\n%s\n", problems[i].sample_input);
    printf("==============================================================================================\n");
    printf("样例输出：\n%s\n", problems[i].sample_output);
    printf("==============================================================================================\n");
    printf("按任意键返回...\n");
    getch();
}

// 按条件搜索试题
void search_problems()
{
    clear();
    char title_keyword[50] = "";
    char desc_keyword[50] = "";
    char difficulty[20] = "";
    char algorithm_keyword[50] = "";
    char buffer[100];
    int i, found_count = 0, id = -1;
    char id_input[20] = "";

    printf("======================================== 试题搜索 =========================================\n");
    printf("提示：直接回车跳过该条件，支持多条件组合查询\n");
    printf("==============================================================================================\n");

    // 展示系统中已有的试题信息，便于用户参考输入
    printf("系统中已有的试题信息：\n");

    // 展示标题
    printf("标题：");
    for (i = 0; i < problem_count; i++)
    {
        printf("%s", problems[i].title);
        if (i < problem_count - 1)
        {
            printf(" | ");
        }
    }
    printf("\n");

    // 展示难度（去重）
    printf("难度：");
    char unique_difficulties[10][20] = {""};
    int difficulty_count = 0;
    for (i = 0; i < problem_count; i++)
    {
        int exists = 0;
        int j;
        for (j = 0; j < difficulty_count; j++)
        {
            if (strcmp(problems[i].difficulty, unique_difficulties[j]) == 0)
            {
                exists = 1;
                break;
            }
        }
        if (!exists)
        {
            strcpy(unique_difficulties[difficulty_count], problems[i].difficulty);
            difficulty_count++;
        }
    }
    for (i = 0; i < difficulty_count; i++)
    {
        printf("%s", unique_difficulties[i]);
        if (i < difficulty_count - 1)
        {
            printf(" | ");
        }
    }
    printf("\n");

    // 展示算法知识点
    printf("算法点：");
    for (i = 0; i < problem_count; i++)
    {
        printf("%s", problems[i].algorithm);
        if (i < problem_count - 1)
        {
            printf(" | ");
        }
    }
    printf("\n\n");

    // 获取用户输入的搜索条件
    printf("请输入题目ID（直接回车跳过）：");
    fflush(stdin); // 清空输入缓冲区
    fgets(id_input, sizeof(id_input), stdin);
    if (id_input[0] != '\n')
    {
        id_input[strcspn(id_input, "\n")] = '\0'; // 去除换行符
        id = atoi(id_input);
    }

    printf("请输入标题关键词：");
    fgets(buffer, sizeof(buffer), stdin);
    if (buffer[0] != '\n')
    {
        buffer[strcspn(buffer, "\n")] = '\0'; // 去除换行符
        strcpy(title_keyword, buffer);
    }

    printf("请输入题干关键词：");
    fgets(buffer, sizeof(buffer), stdin);
    if (buffer[0] != '\n')
    {
        buffer[strcspn(buffer, "\n")] = '\0'; // 去除换行符
        strcpy(desc_keyword, buffer);
    }

    printf("请输入难度（如：简单、中等、困难）：");
    fgets(buffer, sizeof(buffer), stdin);
    if (buffer[0] != '\n')
    {
        buffer[strcspn(buffer, "\n")] = '\0'; // 去除换行符
        strcpy(difficulty, buffer);
    }

    printf("请输入算法知识点关键词：");
    fgets(buffer, sizeof(buffer), stdin);
    if (buffer[0] != '\n')
    {
        buffer[strcspn(buffer, "\n")] = '\0'; // 去除换行符
        strcpy(algorithm_keyword, buffer);
    }

    // 显示搜索结果
    clear();
    printf("======================================== 搜索结果 =========================================\n");
    printf("%-6s %-40s %-15s %-20s\n", "id编号", "标题", "难度", "算法点");
    printf("----------------------------------------------------------------------------------------------\n");

    for (i = 0; i < problem_count; i++)
    {
        int match = 1;

        // 检查ID
        if (id > 0)
        {
            if (problems[i].id != id)
            {
                match = 0;
            }
        }

        // 检查标题关键词
        if (match && strlen(title_keyword) > 0)
        {
            if (strstr(problems[i].title, title_keyword) == NULL)
            {
                match = 0;
            }
        }

        // 检查题干关键词
        if (match && strlen(desc_keyword) > 0)
        {
            if (strstr(problems[i].description, desc_keyword) == NULL)
            {
                match = 0;
            }
        }

        // 检查难度
        if (match && strlen(difficulty) > 0)
        {
            if (strcmp(problems[i].difficulty, difficulty) != 0)
            {
                match = 0;
            }
        }

        // 检查算法知识点
        if (match && strlen(algorithm_keyword) > 0)
        {
            if (strstr(problems[i].algorithm, algorithm_keyword) == NULL)
            {
                match = 0;
            }
        }

        // 如果匹配所有条件，则显示
        if (match)
        {
            printf("%-6d %-40s %-15s %-20s\n",
                   problems[i].id,
                   problems[i].title,
                   problems[i].difficulty,
                   problems[i].algorithm);
            found_count++;
        }
    }

    printf("----------------------------------------------------------------------------------------------\n");
    printf("共找到 %d 道匹配的试题\n", found_count);
    printf("==============================================================================================\n");

    // 询问用户是否查看某道题的详情
    char view_choice[10];
    printf("是否查看某道题的详情？(y/n)：");
    scanf("%s", view_choice);
    if (strcmp(view_choice, "y") == 0 || strcmp(view_choice, "Y") == 0)
    {
        int problem_id;
        printf("请输入要查看的试题id编号：");
        scanf("%d", &problem_id);
        display_problem_details(problem_id);
    }
    else
    {
        printf("按任意键返回...\n");
        getch();
    }
}

// 从TXT文件导入试题
int import_problems_from_txt()
{
    FILE *file = fopen("题目添加.txt", "r");
    if (file == NULL)
    {
        printf("未找到文件 '题目添加.txt'！\n");
        getch();
        return 0;
    }
    
    char buffer[2000];
    int imported_count = 0;
    
    printf("正在从 '题目添加.txt' 导入试题...\n");
    
    // 文件格式：每个题目用空行分隔，每个字段占一行，格式为 "字段名: 内容"
    // 支持的字段：Title, Description, DataRange, SampleInput, SampleOutput, Difficulty, Algorithm, Solution
    
    while (problem_count < MAX_PROBLEMS)
    {
        // 跳过空行
        while (fgets(buffer, sizeof(buffer), file) != NULL)
        {
            if (buffer[0] != '\n' && buffer[0] != '\r')
            {
                break;
            }
        }
        
        if (feof(file))
        {
            break;
        }
        
        Problem new_problem;
        new_problem.id = problem_count + 1;
        sprintf(new_problem.answer_file, "%s%d.c", CODE_FILE_PATH, new_problem.id);
        
        // 初始化字段
        new_problem.title[0] = '\0';
        new_problem.description[0] = '\0';
        new_problem.data_range[0] = '\0';
        new_problem.sample_input[0] = '\0';
        new_problem.sample_output[0] = '\0';
        new_problem.difficulty[0] = '\0';
        new_problem.algorithm[0] = '\0';
        new_problem.solution_description[0] = '\0';
        
        // 读取当前题目
        do
        {
            // 去除行尾换行符
            buffer[strcspn(buffer, "\n\r")] = '\0';
            
            // 解析字段
            if (strncmp(buffer, "Title: ", 7) == 0)
            {
                strncpy(new_problem.title, buffer + 7, sizeof(new_problem.title) - 1);
            }
            else if (strncmp(buffer, "Description: ", 13) == 0)
            {
                strncpy(new_problem.description, buffer + 13, sizeof(new_problem.description) - 1);
            }
            else if (strncmp(buffer, "DataRange: ", 11) == 0)
            {
                strncpy(new_problem.data_range, buffer + 11, sizeof(new_problem.data_range) - 1);
            }
            else if (strncmp(buffer, "SampleInput: ", 13) == 0)
            {
                strncpy(new_problem.sample_input, buffer + 13, sizeof(new_problem.sample_input) - 1);
            }
            else if (strncmp(buffer, "SampleOutput: ", 14) == 0)
            {
                strncpy(new_problem.sample_output, buffer + 14, sizeof(new_problem.sample_output) - 1);
            }
            else if (strncmp(buffer, "Difficulty: ", 12) == 0)
            {
                strncpy(new_problem.difficulty, buffer + 12, sizeof(new_problem.difficulty) - 1);
            }
            else if (strncmp(buffer, "Algorithm: ", 11) == 0)
            {
                strncpy(new_problem.algorithm, buffer + 11, sizeof(new_problem.algorithm) - 1);
            }
            else if (strncmp(buffer, "Solution: ", 10) == 0)
            {
                // 解决方案可能多行，需要特殊处理
                strncpy(new_problem.solution_description, buffer + 10, sizeof(new_problem.solution_description) - 1);
                // 读取后续行，直到遇到空行或文件结束
                while (fgets(buffer, sizeof(buffer), file) != NULL)
                {
                    if (buffer[0] == '\n' || buffer[0] == '\r')
                    {
                        break;
                    }
                    // 去除行尾换行符
                    buffer[strcspn(buffer, "\n\r")] = '\0';
                    // 追加到解决方案
                    if (strlen(new_problem.solution_description) + strlen(buffer) + 2 < sizeof(new_problem.solution_description))
                    {
                        strcat(new_problem.solution_description, "\n");
                        strcat(new_problem.solution_description, buffer);
                    }
                }
                continue; // 跳过后续的fgets
            }
            
            // 读取下一行
        } while (fgets(buffer, sizeof(buffer), file) != NULL && (buffer[0] != '\n' && buffer[0] != '\r'));
        
        // 检查是否所有必填字段都已填写
        if (strlen(new_problem.title) > 0 && strlen(new_problem.description) > 0 && 
            strlen(new_problem.sample_input) > 0 && strlen(new_problem.sample_output) > 0 && 
            strlen(new_problem.difficulty) > 0 && strlen(new_problem.algorithm) > 0)
        {
            // 保存题目
            problems[problem_count] = new_problem;
            problem_count++;
            imported_count++;
            
            setColor(MY_COLOR_SUCCESS);
            printf("成功导入试题：%s\n", new_problem.title);
            setColor(MY_COLOR_DEFAULT);
        }
        else
        {
            setColor(MY_COLOR_ERROR);
            printf("导入失败：题目信息不完整\n");
            setColor(MY_COLOR_DEFAULT);
        }
    }
    
    fclose(file);
    
    setColor(MY_COLOR_SUCCESS);
    printf("导入完成！共导入 %d 道试题\n", imported_count);
    setColor(MY_COLOR_PROMPT);
    printf("按任意键返回...\n");
    setColor(MY_COLOR_DEFAULT);
    getch();
    return imported_count;
}

// 添加新试题
void add_problem()
{
    clear();
    int choice;
    
    setColor(MY_COLOR_TITLE);
    printf("======================================== 添加新试题 =========================================\n");
    setColor(MY_COLOR_PROMPT);
    printf("请选择添加方式：\n");
    setColor(MY_COLOR_MENU);
    printf("1. 键盘输入\n");
    printf("2. 从 TXT 文件导入\n");
    printf("0. 返回上一级\n");
    setColor(MY_COLOR_TITLE);
    printf("==============================================================================================\n");
    setColor(MY_COLOR_PROMPT);
    printf("请输入您的选择：");
    setColor(MY_COLOR_DEFAULT);
    scanf("%d", &choice);
    
    if (choice == 0)
    {
        return;
    }
    else if (choice == 2)
    {
        // 从TXT文件导入
        import_problems_from_txt();
        return;
    }
    else if (choice != 1)
    {
        setColor(MY_COLOR_ERROR);
        printf("无效的选择！\n");
        setColor(MY_COLOR_DEFAULT);
        getch();
        return;
    }
    
    // 键盘输入方式
    Problem new_problem;
    char buffer[2000];
    char save_choice[10];
    
    clear();
    setColor(MY_COLOR_TITLE);
    printf("======================================== 添加新试题 =========================================\n");
    setColor(MY_COLOR_DEFAULT);

    // 自动生成试题ID
    new_problem.id = problem_count + 1;
    setColor(MY_COLOR_INFO);
    printf("新试题ID：%d\n", new_problem.id);
    setColor(MY_COLOR_DEFAULT);

    // 生成标准答案文件路径
    sprintf(new_problem.answer_file, "%s%d.c", CODE_FILE_PATH, new_problem.id);

    // 输入标题
    setColor(MY_COLOR_PROMPT);
    printf("请输入试题标题：");
    setColor(MY_COLOR_DEFAULT);
    fflush(stdin);
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // 去除换行符
    strcpy(new_problem.title, buffer);

    // 输入题干
    printf("请输入试题题干：");
    fflush(stdin);
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // 去除换行符
    strcpy(new_problem.description, buffer);

    // 输入数据范围
    printf("请输入数据范围：");
    fflush(stdin);
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // 去除换行符
    strcpy(new_problem.data_range, buffer);

    // 输入样例输入
    printf("请输入样例输入：");
    fflush(stdin);
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // 去除换行符
    strcpy(new_problem.sample_input, buffer);

    // 输入样例输出
    printf("请输入样例输出：");
    fflush(stdin);
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // 去除换行符
    strcpy(new_problem.sample_output, buffer);

    // 输入难度
    printf("请输入难度（简单/中等/困难）：");
    fflush(stdin);
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // 去除换行符
    strcpy(new_problem.difficulty, buffer);

    // 输入算法点
    printf("请输入算法知识点：");
    fflush(stdin);
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0'; // 去除换行符
    strcpy(new_problem.algorithm, buffer);

    // 输入赛题解析
    printf("请输入赛题解析（输入 'EOF' 结束编辑）：\n");
    fflush(stdin);
    // 清空solution_description
    new_problem.solution_description[0] = '\0';
    while (1)
    {
        fgets(buffer, sizeof(buffer), stdin);
        
        // 检查是否输入了EOF
        if (strcmp(buffer, "EOF\n") == 0 || strcmp(buffer, "eof\n") == 0)
        {
            break;
        }
        
        // 追加到solution_description
        strcat(new_problem.solution_description, buffer);
    }

    // 显示预览
    clear();
    printf("======================================== 试题预览 =========================================\n");
    printf("id编号：%d\n", new_problem.id);
    printf("标题：%s\n", new_problem.title);
    printf("难度：%s\n", new_problem.difficulty);
    printf("算法点：%s\n", new_problem.algorithm);
    printf("题干：%s\n", new_problem.description);
    printf("数据范围：%s\n", new_problem.data_range);
    printf("样例输入：%s\n", new_problem.sample_input);
    printf("样例输出：%s\n", new_problem.sample_output);
    printf("赛题解析：%s\n", new_problem.solution_description);
    printf("标准答案文件：%s\n", new_problem.answer_file);
    printf("==============================================================================================\n");

    // 询问是否保存
    printf("是否将该试题保存到系统中？(是/否)：");
    scanf("%s", save_choice);

    if (strcmp(save_choice, "是") == 0)
    {
        if (problem_count < MAX_PROBLEMS)
        {
            problems[problem_count] = new_problem;
            problem_count++;

            // 生成标准答案文件
            generate_answer_file(new_problem.id);

            printf("试题保存成功！\n");
            printf("按任意键返回...\n");
            getch();
        }
        else
        {
            printf("试题数量已达上限，无法保存！\n");
            printf("按任意键返回...\n");
            getch();
        }
    }
    else
    {
        printf("试题未保存！\n");
        printf("按任意键返回...\n");
        getch();
    }
}

// 删除试题
void delete_problem()
{
    clear();
    int problem_id;
    char confirm_choice[10];
    int i, j, found = 0;

    printf("======================================== 删除试题 =========================================\n");

    // 检查系统中是否有试题
    if (problem_count == 0)
    {
        printf("系统中暂无试题，无法删除！\n");
        printf("按任意键返回...\n");
        getch();
        return;
    }

    // 显示系统中所有存在的赛题ID和标题
    printf("系统中当前存在的试题：\n");
    printf("%-6s %-40s\n", "id编号", "标题");
    printf("----------------------------------------------------------------------------------------------\n");

    for (i = 0; i < problem_count; i++)
    {
        printf("%-6d %-40s\n", problems[i].id, problems[i].title);
    }

    printf("----------------------------------------------------------------------------------------------\n");

    // 提示用户输入要删除的赛题ID
    printf("请输入要删除的试题id编号：");
    scanf("%d", &problem_id);

    // 根据ID查找对应试题
    for (i = 0; i < problem_count; i++)
    {
        if (problems[i].id == problem_id)
        {
            found = 1;
            break;
        }
    }

    // 未找到对应ID的试题
    if (!found)
    {
        printf("未找到id为 %d 的试题！\n", problem_id);
        printf("按任意键返回...\n");
        getch();
        return;
    }

    // 显示要删除的试题详情，让用户确认
    printf("\n======================================== 确认删除 =========================================\n");
    printf("要删除的试题信息：\n");
    printf("id编号：%d\n", problems[i].id);
    printf("标题：%s\n", problems[i].title);
    printf("难度：%s\n", problems[i].difficulty);
    printf("算法点：%s\n", problems[i].algorithm);
    printf("==============================================================================================\n");

    // 提示用户确认是否删除
    printf("确定要删除该试题吗？(是/否)：");
    scanf("%s", confirm_choice);

    // 根据用户选择执行删除或取消操作
    if (strcmp(confirm_choice, "否"))
    {
        // 执行删除操作：将后续试题依次前移
        for (j = i; j < problem_count - 1; j++)
        {
            problems[j] = problems[j + 1];
        }
        // 递减试题数量
        problem_count--;

        printf("试题删除成功！\n");
        printf("按任意键返回...\n");
        getch();
    }
    else
    {
        // 用户取消删除
        printf("取消删除操作！\n");
        printf("按任意键返回...\n");
        getch();
    }
}

// 初始化所有赛题的标准答案文件
void init_answer_files()
{
    // 先扫描curriculum design文件夹中的.c文件
    scan_c_files();
    
    int i;
    for (i = 0; i < problem_count; i++)
    {
        // 如果已经有答案文件路径，跳过
        if (strlen(problems[i].answer_file) > 0)
        {
            continue;
        }

        // 生成文件名，使用 curriculum design 文件夹
        sprintf(problems[i].answer_file, "%s%d.c", CODE_FILE_PATH, problems[i].id);
    }
}

// 竞赛训练功能
void competition_training()
{
    clear();
    int choice, problem_id;

    init_problems();     // 确保试题已初始化
    init_answer_files(); // 初始化标准答案文件

    printf("======================================== 竞赛训练 =========================================\n");
    printf("1. 查看赛题列表\n");
    printf("2. 查看赛题解析\n");
    printf("3. 查看标准答案\n");
    printf("4. 运行标准答案\n");
    printf("5. 编写并运行自己的代码\n");
    printf("0. 返回上一级\n");
    printf("==============================================================================================\n");
    printf("请输入您的选择：");

    scanf("%d", &choice);

    switch (choice)
    {
    case 1:
        // 显示赛题列表
        clear();
        printf("======================================= 竞赛试题列表 =======================================\n");
        printf("%-6s %-40s %-15s %-20s\n", "id编号", "标题", "难度", "算法点");
        printf("----------------------------------------------------------------------------------------------\n");
        int i;
        for (i = 0; i < problem_count; i++)
        {
            printf("%-6d %-40s %-15s %-20s\n",
                   problems[i].id,
                   problems[i].title,
                   problems[i].difficulty,
                   problems[i].algorithm);
        }

        printf("----------------------------------------------------------------------------------------------\n");
        printf("共显示 %d 道试题\n", problem_count);
        printf("==============================================================================================\n");
        printf("按任意键返回...\n");
        getch();
        competition_training();
        break;
    case 2:
        // 查看赛题解析
        clear();

        // 显示所有赛题id和标题
        if (problem_count == 0)
        {
            printf("系统中暂无试题！\n");
            printf("按任意键返回...\n");
            getch();
            competition_training();
            return;
        }

        printf("======================================== 可用试题 =========================================\n");
        printf("%-6s %-40s\n", "id编号", "标题");
        printf("----------------------------------------------------------------------------------------------\n");

        for (i = 0; i < problem_count; i++)
        {
            printf("%-6d %-40s\n", problems[i].id, problems[i].title);
        }

        printf("----------------------------------------------------------------------------------------------\n");
        printf("请输入要查看解析的试题id编号：");
        scanf("%d", &problem_id);

        display_solution(problem_id);
        competition_training();
        break;
    case 3:
        // 查看标准答案
        clear();

        // 显示所有赛题id和标题
        if (problem_count == 0)
        {
            printf("系统中暂无试题！\n");
            printf("按任意键返回...\n");
            getch();
            competition_training();
            return;
        }

        printf("======================================== 可用试题 =========================================\n");
        printf("%-6s %-40s\n", "id编号", "标题");
        printf("----------------------------------------------------------------------------------------------\n");

        for (i = 0; i < problem_count; i++)
        {
            printf("%-6d %-40s\n", problems[i].id, problems[i].title);
        }

        printf("----------------------------------------------------------------------------------------------\n");
        printf("请输入要查看标准答案的试题id编号：");
        scanf("%d", &problem_id);

        view_answer_file(problem_id);
        competition_training();
        break;
    case 4:
        // 运行标准答案
        clear();

        // 显示所有赛题id和标题
        if (problem_count == 0)
        {
            printf("系统中暂无试题！\n");
            printf("按任意键返回...\n");
            getch();
            competition_training();
            return;
        }

        printf("======================================== 可用试题 =========================================\n");
        printf("%-6s %-40s\n", "id编号", "标题");
        printf("----------------------------------------------------------------------------------------------\n");

        for (i = 0; i < problem_count; i++)
        {
            printf("%-6d %-40s\n", problems[i].id, problems[i].title);
        }

        printf("----------------------------------------------------------------------------------------------\n");
        printf("请输入要运行标准答案的试题id编号：");
        scanf("%d", &problem_id);

        compile_and_run_answer(problem_id);
        printf("按任意键返回...\n");
        getch();
        competition_training();
        break;
    case 5:
        // 编写并运行自己的代码
        clear();

        // 显示所有赛题id和标题
        if (problem_count == 0)
        {
            printf("系统中暂无试题！\n");
            printf("按任意键返回...\n");
            getch();
            competition_training();
            return;
        }

        printf("======================================== 可用试题 =========================================\n");
        printf("%-6s %-40s\n", "id编号", "标题");
        printf("----------------------------------------------------------------------------------------------\n");

        for (i = 0; i < problem_count; i++)
        {
            printf("%-6d %-40s\n", problems[i].id, problems[i].title);
        }

        printf("----------------------------------------------------------------------------------------------\n");
        printf("请输入要编写代码的试题id编号：");
        scanf("%d", &problem_id);

        write_and_run_user_code(problem_id);
        competition_training();
        break;
    case 0:
        printf("返回系统主菜单...\n");
        Sleep(500);
        return;
    default:
        printf("请输入正确的选择！\n");
        getch();
        competition_training();
        break;
    }
}

// 显示赛题解析
void display_solution(int id)
{
    clear();
    int i, found = 0;

    // 查找对应id的试题
    for (i = 0; i < problem_count; i++)
    {
        if (problems[i].id == id)
        {
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("未找到id为 %d 的试题！\n", id);
        printf("按任意键返回...\n");
        getch();
        return;
    }

    // 显示赛题解析
    printf("======================================= 赛题解析 =======================================\n");
    printf("id编号：%d\n", problems[i].id);
    printf("标题：%s\n", problems[i].title);
    printf("难度：%s\n", problems[i].difficulty);
    printf("算法点：%s\n", problems[i].algorithm);
    printf("==============================================================================================\n");
    printf("题干：\n%s\n", problems[i].description);
    printf("==============================================================================================\n");
    printf("数据范围：\n%s\n", problems[i].data_range);
    printf("==============================================================================================\n");
    printf("样例输入：\n%s\n", problems[i].sample_input);
    printf("样例输出：\n%s\n", problems[i].sample_output);
    printf("==============================================================================================\n");
    printf("详细解析：\n%s\n", problems[i].solution_description);
    printf("==============================================================================================\n");
    printf("按任意键返回...\n");
    getch();
}

// 从赛题解析中提取代码，生成标准答案文件
void generate_answer_file(int id)
{
    int i, found = 0;
    for (i = 0; i < problem_count; i++)
    {
        if (problems[i].id == id)
        {
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("未找到id为 %d 的试题！\n", id);
        return;
    }

    // 生成文件名id.c
    char filename[100];
    sprintf(filename, "%s%d.c", CODE_FILE_PATH, id);

    // 更新answer_file字段
    strcpy(problems[i].answer_file, filename);

    // 检查文件是否存在，存在则直接使用，不存在则提示用户添加
    FILE *file = fopen(filename, "r");
    if (file != NULL)
    {
        // 文件存在，直接关闭（已经能读取到）
        fclose(file);
        printf("已找到标准答案文件：%s\n", filename);
    }
    else
    {
        // 文件不存在，提示用户添加
        printf("未找到 %s，请将答案文件命名为 %d.c 并放在程序文件夹中！\n", filename, id);
    }
    return;
}

// 编写并运行自己的代码，并与标准答案比对
void write_and_run_user_code(int problem_id)
{
    int i, found = 0;
    char user_code_file[100];
    char user_exe_file[50];
    char user_output_file[100];
    char std_output_file[100];
    char compile_cmd[200];
    char run_cmd[200];
    char input_file[100];
    char buffer[1024];
    FILE *file;
    int compile_result, run_result;
    
    // 查找对应的试题
    for (i = 0; i < problem_count; i++)
    {
        if (problems[i].id == problem_id)
        {
            found = 1;
            break;
        }
    }
    
    if (!found)
    {
        printf("未找到id为 %d 的试题！\n", problem_id);
        getch();
        return;
    }
    
    // 显示试题信息
    clear();
    printf("======================================== 试题信息 =========================================\n");
    printf("id编号：%d\n", problems[i].id);
    printf("标题：%s\n", problems[i].title);
    printf("题干：%s\n", problems[i].description);
    printf("样例输入：%s\n", problems[i].sample_input);
    printf("样例输出：%s\n", problems[i].sample_output);
    printf("==============================================================================================\n");
    
    // 直接使用文件名，不包含路径
    // 因为所有文件都会在当前目录生成
    sprintf(user_code_file, "user_%d.c", problem_id);
    sprintf(user_exe_file, "user_%d.exe", problem_id);
    sprintf(user_output_file, "user_%d_output.txt", problem_id);
    sprintf(std_output_file, "std_%d_output.txt", problem_id);
    sprintf(input_file, "input_%d.txt", problem_id);
    
    // 将样例输入保存到文件
    file = fopen(input_file, "w");
    if (file != NULL)
    {
        fprintf(file, "%s", problems[i].sample_input);
        fclose(file);
    }
    
    // 让用户编写代码
    printf("请编写您的代码，输入 'EOF' 结束编辑：\n");
    printf("==============================================================================================\n");
    
    file = fopen(user_code_file, "w");
    if (file == NULL)
    {
        printf("无法创建文件 %s！\n", user_code_file);
        getch();
        return;
    }
    
    // 读取用户输入的代码，直到输入EOF为止
    while (1)
    {
        fgets(buffer, sizeof(buffer), stdin);
        
        // 检查是否输入了EOF
        if (strcmp(buffer, "EOF\n") == 0 || strcmp(buffer, "eof\n") == 0)
        {
            break;
        }
        
        // 写入文件
        fprintf(file, "%s", buffer);
    }
    
    fclose(file);
    
    // 编译用户代码
    printf("==============================================================================================\n");
    printf("正在编译您的代码...\n");
    sprintf(compile_cmd, "gcc -o %s %s", user_exe_file, user_code_file);
    compile_result = system(compile_cmd);
    
    if (compile_result != 0)
    {
        printf("编译失败！请检查您的代码。\n");
        getch();
        return;
    }
    
    printf("编译成功！\n");
    
    // 运行用户代码并保存输出
    printf("正在运行您的代码...\n");
    // 直接使用文件名运行，不处理路径
    sprintf(run_cmd, "%s < %s > %s", user_exe_file, input_file, user_output_file);
    run_result = system(run_cmd);
    
    if (run_result != 0)
    {
        printf("运行出错！请检查您的代码。\n");
        getch();
        return;
    }
    
    printf("运行成功！\n");
    
    // 运行标准答案代码并保存输出
    printf("正在运行标准答案...\n");
    
    // 直接从当前文件夹中读取对应id的.c文件作为标准答案 - 简化版：直接使用文件名
    char std_code_file[100];
    sprintf(std_code_file, "%d.c", problem_id);
    
    // 检查标准答案文件是否存在
    FILE *std_code_fp = fopen(std_code_file, "r");
    if (std_code_fp == NULL)
    {
        printf("未找到标准答案文件 %s！\n", std_code_file);
        getch();
        return;
    }
    fclose(std_code_fp);
    
    // 编译标准答案直接使用文件名
    char std_exe_file[50];
    sprintf(std_exe_file, "std_%d.exe", problem_id);
    sprintf(compile_cmd, "gcc -o %s %s", std_exe_file, std_code_file);
    compile_result = system(compile_cmd);
    
    if (compile_result != 0)
    {
        printf("标准答案编译失败！\n");
        getch();
        return;
    }
    
    // 运行标准答案直接使用文件名运行
    sprintf(run_cmd, "%s < %s > %s", std_exe_file, input_file, std_output_file);
    run_result = system(run_cmd);
    
    if (run_result != 0)
    {
        printf("标准答案运行出错！\n");
        getch();
        return;
    }
    
    // 比较输出结果
    printf("正在比较输出结果...\n");
    
    // 读取用户输出
    FILE *user_fp = fopen(user_output_file, "r");
    FILE *std_fp = fopen(std_output_file, "r");
    
    if (user_fp == NULL || std_fp == NULL)
    {
        printf("无法打开输出文件！\n");
        if (user_fp != NULL) fclose(user_fp);
        if (std_fp != NULL) fclose(std_fp);
        getch();
        return;
    }
    
    // 比较文件内容
    int correct = 1;
    while (1)
    {
        char user_line[1024] = "";
        char std_line[1024] = "";
        
        // 读取一行用户输出
        if (fgets(user_line, sizeof(user_line), user_fp) == NULL)
        {
            // 用户输出结束，检查标准答案是否也结束
            if (fgets(std_line, sizeof(std_line), std_fp) != NULL)
            {
                // 检查标准答案剩余内容是否只有空白字符
                std_line[strcspn(std_line, "\n\r")] = '\0';
                if (strlen(std_line) > 0)
                {
                    correct = 0;
                }
            }
            break;
        }
        
        // 读取一行标准答案输出
        if (fgets(std_line, sizeof(std_line), std_fp) == NULL)
        {
            // 检查用户输出剩余内容是否只有空白字符
            user_line[strcspn(user_line, "\n\r")] = '\0';
            if (strlen(user_line) > 0)
            {
                correct = 0;
            }
            break;
        }
        
        // 去除行尾的换行符和空格进行比较
        user_line[strcspn(user_line, "\n\r")] = '\0';
        std_line[strcspn(std_line, "\n\r")] = '\0';
        
        // 去除行尾的空格和制表符
        while (strlen(user_line) > 0 && (user_line[strlen(user_line)-1] == ' ' || user_line[strlen(user_line)-1] == '\t'))
        {
            user_line[strlen(user_line)-1] = '\0';
        }
        while (strlen(std_line) > 0 && (std_line[strlen(std_line)-1] == ' ' || std_line[strlen(std_line)-1] == '\t'))
        {
            std_line[strlen(std_line)-1] = '\0';
        }
        
        // 比较内容
        if (strcmp(user_line, std_line) != 0)
        {
            correct = 0;
            break;
        }
    }
    
    fclose(user_fp);
    fclose(std_fp);
    
    // 显示比较结果
    printf("==============================================================================================\n");
    if (correct)
    {
        printf("\t\t\t\t答案正确！\n");
        
        // 更新用户信息AC题目数、提交次数和分数
        if (logged_in_index >= 0) // 确保用户已登录
        {
            // 检查是否已经AC过该题目
            int already_ac = 0;
            int j;
            for (j = 0; j < users[logged_in_index].solved_count; j++)
            {
                if (users[logged_in_index].solved_problem_ids[j] == problem_id)
                {
                    already_ac = 1;
                    break;
                }
            }
            
            if (!already_ac)
            {
                // 更新AC数、提交次数和分数
                users[logged_in_index].solved_problems++;
                users[logged_in_index].total_submissions++;
                users[logged_in_index].score += 100; // AC一次加100分
                
                // 添加到已AC题目列表
                if (users[logged_in_index].solved_count < MAX_SOLVED_PROBLEMS)
                {
                    users[logged_in_index].solved_problem_ids[users[logged_in_index].solved_count] = problem_id;
                    users[logged_in_index].solved_count++;
                }
                
                printf("\t\t\t\t恭喜！AC +1，得分 +100\n");
                printf("\t\t\t\t当前AC数：%d\n", users[logged_in_index].solved_problems);
                printf("\t\t\t\t当前分数：%d\n", users[logged_in_index].score);
            }
            else
            {
                // 只增加提交次数
                users[logged_in_index].total_submissions++;
                printf("\t\t\t\t该题目您已经AC过了！\n");
                printf("\t\t\t\t提交次数 +1\n");
                printf("\t\t\t\t当前AC数：%d\n", users[logged_in_index].solved_problems);
                printf("\t\t\t\t当前分数：%d\n", users[logged_in_index].score);
            }
            
            // 保存更新后的用户信息到文件
            saveusers();
        }
    }
    else
    {
        printf("\t\t\t\t答案有误，请核查你的代码！\n");
        
        // 更新用户信息：仅增加提交次数
        if (logged_in_index >= 0) // 确保用户已登录
        {
            users[logged_in_index].total_submissions++;
            
            printf("\t\t\t\t提交次数 +1\n");
            printf("\t\t\t\t当前提交次数：%d\n", users[logged_in_index].total_submissions);
            
            // 保存更新后的用户信息到文件
            saveusers();
        }
        
        // 显示输出对比
        printf("\n======================================== 输出对比 =========================================\n");
        printf("\t\t您的输出\t\t\t标准答案\n");
        printf("----------------------------------------------------------------------------------------------\n");
        
        user_fp = fopen(user_output_file, "r");
        std_fp = fopen(std_output_file, "r");
        
        if (user_fp != NULL && std_fp != NULL)
        {
            while (1)
            {
                char user_line[1024] = "";
                char std_line[1024] = "";
                
                int user_read = fgets(user_line, sizeof(user_line), user_fp) != NULL;
                int std_read = fgets(std_line, sizeof(std_line), std_fp) != NULL;
                
                if (!user_read && !std_read) break;
                
                // 去除换行符
                if (user_read) user_line[strcspn(user_line, "\n\r")] = '\0';
                if (std_read) std_line[strcspn(std_line, "\n\r")] = '\0';
                
                printf("\t\t%-20s\t\t%-20s\n", user_read ? user_line : "<无>", std_read ? std_line : "<无>");
            }
            
            fclose(user_fp);
            fclose(std_fp);
        }
    }
    
    // 清理临时文件
    remove(user_code_file);
    remove(user_exe_file);
    remove(user_output_file);
    remove(std_exe_file);
    remove(std_output_file);
    remove(input_file);
    
    printf("==============================================================================================\n");
    printf("按任意键返回...\n");
    getch();
}

// 编译并运行标准答案文件
void compile_and_run_answer(int id)
{
    int i, found = 0;
    for (i = 0; i < problem_count; i++)
    {
        if (problems[i].id == id)
        {
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("未找到id为 %d 的试题！\n", id);
        return;
    }

    // 检查answer_file是否存在
    if (strlen(problems[i].answer_file) == 0)
    {
        printf("未找到标准答案文件，正在生成...\n");
        generate_answer_file(id);
    }

    // 编译代码
    char compile_cmd[150];
    char exe_filename[20];
    sprintf(exe_filename, "%d.exe", id);
    sprintf(compile_cmd, "gcc -o %s %s", exe_filename, problems[i].answer_file);

    printf("正在编译 %s...\n", problems[i].answer_file);
    int compile_result = system(compile_cmd);

    if (compile_result != 0)
    {
        printf("编译失败！\n");
        return;
    }

    printf("编译成功！正在运行...\n\n");

    // 运行可执行文件
    char run_cmd[100];
    sprintf(run_cmd, "%s", exe_filename);

    // 如果有样例输入，将其重定向到程序
    if (strlen(problems[i].sample_input) > 0)
    {
        // 创建临时输入文件
        char input_file[20];
        sprintf(input_file, "%d_input.txt", id);
        FILE *input_fp = fopen(input_file, "w");
        if (input_fp != NULL)
        {
            fprintf(input_fp, "%s", problems[i].sample_input);
            fclose(input_fp);

            // 更新运行命令，添加输入重定向
            sprintf(run_cmd, "%s < %s", exe_filename, input_file);
        }
    }

    // 执行运行命令
    int run_result = system(run_cmd);

    if (run_result != 0)
    {
        printf("\n程序运行出错！\n");
    }
    else
    {
        printf("\n程序运行成功！\n");
    }

    // 清理临时文件
    remove(exe_filename);
    char input_file[20];
    sprintf(input_file, "%d_input.txt", id);
    remove(input_file);
}

// 查看标准答案文件内容
void view_answer_file(int id)
{
    int i, found = 0;
    for (i = 0; i < problem_count; i++)
    {
        if (problems[i].id == id)
        {
            found = 1;
            break;
        }
    }

    if (!found)
    {
        printf("未找到id为 %d 的试题！\n", id);
        getch();
        return;
    }

    // 检查answer_file是否存在
    if (strlen(problems[i].answer_file) == 0)
    {
        printf("未找到标准答案文件，正在生成...\n");
        generate_answer_file(id);
    }

    // 打开文件
    FILE *file = fopen(problems[i].answer_file, "r");
    if (file == NULL)
    {
        printf("无法打开文件 %s！\n", problems[i].answer_file);
        getch();
        return;
    }

    clear();
    printf("======================================= 标准答案 =======================================\n");
    printf("题目：%s\n", problems[i].title);
    printf("文件：%s\n", problems[i].answer_file);
    printf("==============================================================================================\n");

    // 读取并显示文件内容
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), file) != NULL)
    {
        printf("%s", buffer);
    }

    fclose(file);
    printf("==============================================================================================\n");
    printf("按任意键返回...\n");
    getch();
}

// 试题菜单
void problem_menu()
{
    int choice, problem_id;

    init_problems(); // 初始化试题

    while (1)
    {
        clear();
        printf("======================================== 题库管理 =========================================\n");
        printf("1. 查看试题列表\n");
        printf("2. 查看试题详情\n");
        printf("3. 搜索试题\n");
        printf("4. 添加新试题\n");
        printf("5. 删除试题\n");
        printf("0. 返回上一级\n");
        printf("==============================================================================================\n");
        printf("请输入您的选择：");

        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            display_problem_list();
            break;
        case 2:
            clear();
            printf("======================================== 可用试题 =========================================\n");
            printf("%-6s %-40s\n", "id编号", "标题");
            printf("----------------------------------------------------------------------------------------------\n");
            int i;
            for (i = 0; i < problem_count; i++)
            {
                printf("%-6d %-40s\n", problems[i].id, problems[i].title);
            }
            printf("----------------------------------------------------------------------------------------------\n");
            printf("请输入要查看的试题编号：");
            scanf("%d", &problem_id);
            display_problem_details(problem_id);
            break;
        case 3:
            search_problems();
            break;
        case 4:
            add_problem();
            break;
        case 5:
            delete_problem();
            break;
        case 0:
            printf("返回系统主菜单...\n");
            Sleep(500);
            return;
        default:
            printf("请输入正确的选择！\n");
            getch();
            break;
        }
    }
}



//用户菜单
void user_menu() {
    srand((unsigned int)time(NULL));//初始化随机数
    char menuinput[20];
    int choice;
    if(code_verified==0)//未通过验证码验证
    {
        int verify_result=0;
        while(1)
        {
            verify_result=verify_code();
            if(verify_result==1)
            {
                code_verified=1;
                //不在改变
                break;
            }
            else if(verify_result==-1)
            {
                clear();
                setColor(MY_COLOR_INFO);
                printf("退出验证码验证，进入用户管理菜单...\n");
                Sleep(500);
                setColor(MY_COLOR_DEFAULT);
                break;
            }
        }
    }
    while (1) {
        clear();
        setColor(MY_COLOR_TITLE);
        printf("========================================\n");
        printf("*           用户管理菜单              *\n");
        printf("========================================\n");
        setColor(MY_COLOR_MENU);
        printf("1. 用户登录\n");
        printf("2. 用户注册\n");
        printf("3. 修改密码\n");
        printf("4. 删除用户（仅管理员）\n");
        printf("0. 退出系统\n");
        setColor(MY_COLOR_TITLE);
        printf("========================================\n");
        setColor(MY_COLOR_PROMPT);
        printf("请输入您的选择：");
        setColor(MY_COLOR_DEFAULT);
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                login();
                break;
            case 2:
                register_user();
                break;
            case 3:
                modify_password();
                break;
            case 4:
                setColor(MY_COLOR_WARNING);
                printf("请先以管理员身份登录！\n");
                setColor(MY_COLOR_DEFAULT);
                getch(); 
			break;
            case 0:
                clear();
                setColor(MY_COLOR_INFO);
                printf("感谢使用，再见！\n");
                Sleep(1000);
                setColor(MY_COLOR_DEFAULT);
                exit(0);
            default:
                setColor(MY_COLOR_ERROR);
                printf("请输入正确的选择！\n");
                setColor(MY_COLOR_DEFAULT);
                getch();
        }
    }
}

void adminmenu()
{
    int choice;
    while(1)
    {
        clear();
        setColor(MY_COLOR_TITLE);
        printf("========================================\n");
        printf("*           系统主菜单                *\n");
        printf("========================================\n");
        setColor(MY_COLOR_MENU);
        printf("1. 个人信息\n");
        printf("2. ACM竞赛\n");
        printf("3. 题库管理\n");
        printf("4. 竞赛训练\n"); 
        printf("5. 用户管理（注册/修改/删除）\n"); 
        printf("0. 退出登录\n");
        setColor(MY_COLOR_TITLE);
        printf("========================================\n");
        setColor(MY_COLOR_PROMPT);
        printf("请输入您的选择：");
        setColor(MY_COLOR_DEFAULT);
        scanf("%d",&choice);
        switch (choice) {
            case 1:
                clear();
                setColor(MY_COLOR_TITLE);
                printf("========================================\n");
                printf("*           个人信息                *\n");
                printf("========================================\n");
                setColor(MY_COLOR_INFO);
                printf("用户名：%s\n", users[logged_in_index].username);
                printf("用户类型：管理员\n");
                printf("AC题目数：%d\n", users[logged_in_index].solved_problems);
                printf("提交次数：%d\n", users[logged_in_index].total_submissions);
                printf("分数：%d\n", users[logged_in_index].score);
                setColor(MY_COLOR_PROMPT);
                printf("\n按任意键返回...\n");
                setColor(MY_COLOR_DEFAULT);
                getch();
                break;
            case 2:
                comp_intro_menu();
                main_menu();
                break;
            case 3:
            	problem_menu();
            	main_menu();
            	break;
        	case 4:
        		competition_training(); 
                main_menu();
				break;
            case 5:
                // 管理员专属菜单
                while (1) {	
                    clear();
                    printf("========================================\n");
                    printf("*           管理员-用户管理            *\n");
                    printf("========================================\n");
                    printf("1. 注册新用户\n");
                    printf("2. 修改用户密码\n");
                    printf("3. 删除用户\n");
                    printf("0. 返回上一级\n");
                    printf("========================================\n");
                    printf("请输入选择：");
                    scanf("%d", &choice);
                    switch (choice) {
                        case 1:
                            register_user();
                            break;
                        case 2:
                            modify_password();
                            break;
                        case 3:
                            delete_user();
                            break;
                        case 0:
                            goto adminmenu_return;
                        default:
                            printf("输入错误！\n");
                            getch();
                    }
                }
                adminmenu_return:
                break;
            case 0:
                logged_in_index = -1;
                setColor(MY_COLOR_SUCCESS);
                printf("退出登录成功！返回用户管理菜单...\n");
                setColor(MY_COLOR_DEFAULT);
                Sleep(1000);
                return;
            default:
                setColor(MY_COLOR_ERROR);
                printf("输入错误！\n");
                setColor(MY_COLOR_DEFAULT);
                getch();
        }
    } 
}

void coachmenu()
{
    int choice;
    while (1) {
        clear();
        setColor(MY_COLOR_TITLE);
        printf("========================================\n");
        printf("*             教练主菜单              *\n");
        printf("========================================\n");
        setColor(MY_COLOR_MENU);
        printf("1. 个人信息\n");
        printf("2. ACM竞赛\n");
        printf("3. 题库管理\n");
        printf("4. 竞赛训练\n"); 
        printf("5. 用户管理（仅注册/修改密码）\n");
        printf("0. 退出登录\n");
        setColor(MY_COLOR_TITLE);
        printf("========================================\n");
        setColor(MY_COLOR_PROMPT);
        printf("请输入您的选择：");
        setColor(MY_COLOR_DEFAULT);
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                clear();
                setColor(MY_COLOR_TITLE);
                printf("========================================\n");
                printf("*           个人信息                *\n");
                printf("========================================\n");
                setColor(MY_COLOR_INFO);
                printf("用户名：%s\n", users[logged_in_index].username);
                printf("用户类型：教练\n");
                printf("AC题目数：%d\n", users[logged_in_index].solved_problems);
                printf("提交次数：%d\n", users[logged_in_index].total_submissions);
                printf("分数：%d\n", users[logged_in_index].score);
                setColor(MY_COLOR_PROMPT);
                printf("\n按任意键返回...\n");
                setColor(MY_COLOR_DEFAULT);
                getch();
                break;
            case 2:
                comp_intro_menu();
                main_menu();
                break;
            case 3:
                problem_menu();
                main_menu();
                break;
            case 4:
            	competition_training();
            	main_menu();
            	break;
            case 5:
                // 教练用户管理子菜单（无删除权限）
                while (1) {
                    clear();
                    printf("========================================\n");
                    printf("*             教练-用户管理            *\n");
                    printf("========================================\n");
                    printf("1. 注册新用户\n");
                    printf("2. 修改用户密码\n");
                    printf("0. 返回上一级\n");
                    printf("========================================\n");
                    printf("请输入选择：");
                    scanf("%d", &choice);
                    switch (choice) {
                        case 1:
                            register_user();
                            break;
                        case 2:
                            modify_password();
                            break;
                        case 0:
                            goto coachmenu_return;
                        default:
                            printf("输入错误！\n");
                            getch();
                    }
                }
                coachmenu_return:
                break;
            case 0:
                logged_in_index = -1;
                printf("退出登录成功！返回用户管理菜单...\n");
                Sleep(1000);
                return;
            default:
                printf("输入错误！\n");
                getch();
        }
    }
}


void normalusermenu() {
    int choice;
    while (1) {
        clear();
        setColor(MY_COLOR_TITLE);
        printf("========================================\n");
        printf("*           普通用户主菜单            *\n");
        printf("========================================\n");
        setColor(MY_COLOR_MENU);
        printf("1. 个人信息\n");
        printf("2. ACM竞赛\n");
        printf("3. 题库管理\n");
        printf("4. 竞赛训练\n");
        printf("0. 退出登录\n");
        setColor(MY_COLOR_TITLE);
        printf("========================================\n");
        setColor(MY_COLOR_PROMPT);
        printf("请输入您的选择：");
        setColor(MY_COLOR_DEFAULT);
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                clear();
                setColor(MY_COLOR_TITLE);
                printf("========================================\n");
                printf("*           个人信息                *\n");
                printf("========================================\n");
                setColor(MY_COLOR_INFO);
                printf("用户名：%s\n", users[logged_in_index].username);
                printf("用户类型：普通用户\n");
                printf("AC题目数：%d\n", users[logged_in_index].solved_problems);
                printf("提交次数：%d\n", users[logged_in_index].total_submissions);
                printf("分数：%d\n", users[logged_in_index].score);
                setColor(MY_COLOR_PROMPT);
                printf("\n按任意键返回...\n");
                setColor(MY_COLOR_DEFAULT);
                getch();
                break;
            case 2:
                comp_intro_menu();
                main_menu();
                break;
            case 3:
            	problem_menu();
            	main_menu();
            	break;
            case 4:
            	competition_training();
            	main_menu();
            	break;
            case 0:
                logged_in_index = -1;
                printf("退出登录成功！返回用户管理菜单...\n");
                Sleep(1000);
                return;
            default:
                printf("输入错误！\n");
                getch();
        }
    }
}

//主菜单
void main_menu() {
    clear();
    printf("========================================\n");
    printf("*           系统主菜单                *\n");
    printf("========================================\n");
    printf("1. 个人信息\n");
    printf("2. ACM竞赛\n");
    printf("3. 题库管理\n");
    printf("4. 竞赛训练\n"); 
    printf("0. 退出登录\n");
    printf("========================================\n");
    printf("请输入您的选择：");
    
    int choice;
    scanf("%d", &choice);
    
    switch (choice) {
        case 1:
            clear();
            printf("========================================\n");
            printf("*           个人信息                *\n");
            printf("========================================\n");
            printf("用户名：%s\n", users[logged_in_index].username);
            printf("用户类型：%s\n", users[logged_in_index].type == ADMIN ? "管理员" : 
                           users[logged_in_index].type == COACH ? "教练" : "普通用户");
            printf("AC题目数：%d\n", users[logged_in_index].solved_problems);
            printf("提交次数：%d\n", users[logged_in_index].total_submissions);
            printf("分数：%d\n", users[logged_in_index].score);
            printf("\n按任意键返回...\n");
            getch();
            main_menu();
            break;
        case 2:
            comp_intro_menu();
            main_menu();
            break;
        case 3:
            problem_menu();
            main_menu();
            break;
        case 4:
        	competition_training();
        	main_menu();
        	break;
        	
        case 0:
            logged_in_index = -1;
            printf("退出登录成功！返回用户管理菜单...\n");
            Sleep(1000);
            return;
        default:
            printf("请输入正确的选择！\n");
            getch();
            main_menu();
    }
}

//读取并显示赛事介绍
void read_comp_intro() {
    FILE *file = fopen("赛事介绍.txt", "r");
    char buffer[1024];
    if (file == NULL) {
        printf("文件不存在！\n");
        return;
    }
    
    clear();
    printf("========================================\n");
    printf("*         赛事介绍                    *\n");
    printf("========================================\n");
    
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }
    
    fclose(file);
    printf("\n========================================\n");
    printf("按任意键返回...\n");
    
    getch();
}

//读取并显示参赛规则
void read_comp_rule() {
    FILE *file = fopen("参赛规则.txt", "r");
    char buffer[1024];
    if (file == NULL) {
        printf("文件不存在！\n");
        return;
    }
    
    clear();
    printf("========================================\n");
    printf("*         参赛规则                    *\n");
    printf("========================================\n");
    
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }
    
    fclose(file);
    printf("\n========================================\n");
    printf("按任意键返回...\n");
    getch();
}

//读取并显示评分标准
void read_rating_standard() {
    FILE *file = fopen("评分标准.txt", "r");
    char buffer[1024];
    if (file == NULL) {
        printf("文件不存在！\n");
        return;
    }
    
    clear();
    printf("========================================\n");
    printf("*         评分标准                    *\n");
    printf("========================================\n");
    
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }
    
    fclose(file);
    printf("\n========================================\n");
    printf("按任意键返回...\n");
    getch();
}

//读取并显示赛事构成
void read_comp_structure() {
    FILE *file = fopen("赛事构成.txt", "r");
    char buffer[1024];
    if (file == NULL) {
        printf("文件不存在！\n");
        return;
    }
    
    clear();
    printf("========================================\n");
    printf("*         赛事构成                    *\n");
    printf("========================================\n");
    
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }
    
    fclose(file);
    printf("\n========================================\n");
    printf("按任意键返回...\n");
    getch();
}

void load_winners() {
    FILE *file = fopen("历届获奖.txt", "r");
    char line[512]; //字符缓冲区 
    int i; 
    if (file == NULL) {
        printf("提示：未找到「历届获奖.txt」文件，请放置在程序同级目录！\n");
        Sleep(1000);
        return;
    }
    
    winner_count = 0;
    
    while (fgets(line, sizeof(line), file) != NULL && winner_count < MAX_WINNERS) {
        // 去除行尾换行符&回车符
        int len = strlen(line);
        if (len > 0) {
            if (line[len-1] == '\n') line[len-1] = '\0';
            if (len>1&&line[len-2] == '\r') line[len-2] = '\0';
        }
        
        // 按Tab键
        char *token = strtok(line, "\t");
        if (token == NULL) continue;
        strncpy(winners[winner_count].year, token, sizeof(winners[winner_count].year)-1);
        winners[winner_count].year[sizeof(winners[winner_count].year)-1] = '\0';
        
        // 决赛地点
        token = strtok(NULL, "\t");
        if (token == NULL) continue;
        strncpy(winners[winner_count].location, token, sizeof(winners[winner_count].location)-1);
        winners[winner_count].location[sizeof(winners[winner_count].location)-1] = '\0';
        
        // 大学
        token = strtok(NULL, "\t");
        if (token == NULL) continue;
        strncpy(winners[winner_count].university, token, sizeof(winners[winner_count].university)-1);
        winners[winner_count].university[sizeof(winners[winner_count].university)-1] = '\0';
        
        // 国家
        token = strtok(NULL, "\t");
        if (token == NULL) continue;
        strncpy(winners[winner_count].country, token, sizeof(winners[winner_count].country)-1);
        winners[winner_count].country[sizeof(winners[winner_count].country)-1] = '\0';
        
        // 队员
        token = strtok(NULL, "\t");
        if (token != NULL) {
            strncpy(winners[winner_count].team, token, sizeof(winners[winner_count].team)-1);
            winners[winner_count].team[sizeof(winners[winner_count].team)-1] = '\0';
        }
        
        // 教练
        token = strtok(NULL, "\t");
        if (token != NULL) {
            strncpy(winners[winner_count].coach, token, sizeof(winners[winner_count].coach)-1);
            winners[winner_count].coach[sizeof(winners[winner_count].coach)-1] = '\0';
        }
        
        winner_count++;
    }
    
    fclose(file);
    printf("成功加载 %d 条获奖记录！\n", winner_count);
    Sleep(500);
}

// 显示历届获奖信息
void display_winners() {
    clear();
    int i; 
    printf("======================================= 历届ACM获奖情况 =======================================\n");
    printf("%-12s %-20s %-30s %-10s %-30s %-15s\n", 
           "年份", "决赛地点", "冠军大学", "国家", "队员", "教练");
    printf("------------------------------------------------------------------------------------------------\n");
    
    for (i = 0; i < winner_count; i++) { 
        printf("%-12s %-20s %-30s %-10s %-30s %-15s\n", 
               winners[i].year,
               winners[i].location,
               winners[i].university,
               winners[i].country,
               winners[i].team,
               winners[i].coach);
    }
    
    printf("------------------------------------------------------------------------------------------------\n");
    printf("共显示 %d 条获奖记录\n", winner_count);
    printf("================================================================================================\n");
    printf("按任意键返回...\n");
    getch();
}

// 查询历届获奖信息
void search_winners() {
    clear();
    int choice, found, i; 
    char keyword[100];
    printf("======================================== 获奖信息查询 =========================================\n");
    printf("1. 按年份查询\n");
    printf("2. 按决赛地点查询\n");
    printf("3. 按冠军大学查询\n");
    printf("4. 按国家查询\n");
    printf("5. 按队员查询\n");
    printf("6. 按教练查询\n");
    printf("0. 返回上一级\n");
    printf("================================================================================================\n");
    printf("请输入您的选择：");
    
    scanf("%d", &choice);
    if (choice == 0) return;
    
    clear();
    printf("======================================= 查询结果 =======================================\n");
    printf("%-12s %-20s %-30s %-10s %-30s %-15s\n", 
           "年份", "决赛地点", "冠军大学", "国家", "队员", "教练");
    printf("------------------------------------------------------------------------------------------------\n");
    
    found = 0;
    
    switch (choice) {
        case 1: // 按年份查询
            printf("请输入要查询的年份（如2024、2024.4）：");
            scanf("%s", keyword);
            for (i = 0; i < winner_count; i++) { 
                if (strstr(winners[i].year, keyword) != NULL) {
                    printf("%-12s %-20s %-30s %-10s %-30s %-15s\n", 
                           winners[i].year, winners[i].location, winners[i].university,
                           winners[i].country, winners[i].team, winners[i].coach);
                    found = 1;
                }
            }
            break;
        case 2: // 按决赛地点查询
            printf("请输入要查询的决赛地点：");
            scanf("%s", keyword);
            for (i = 0; i < winner_count; i++) { 
                if (strstr(winners[i].location, keyword) != NULL) {
                    printf("%-12s %-20s %-30s %-10s %-30s %-15s\n", 
                           winners[i].year, winners[i].location, winners[i].university,
                           winners[i].country, winners[i].team, winners[i].coach);
                    found = 1;
                }
            }
            break;
        case 3: // 按冠军大学查询 
            printf("请输入要查询的冠军大学：");
            scanf("%s", keyword);
            for (i = 0; i < winner_count; i++) { 
                if (strstr(winners[i].university, keyword) != NULL) {
                    printf("%-12s %-20s %-30s %-10s %-30s %-15s\n", 
                           winners[i].year, winners[i].location, winners[i].university,
                           winners[i].country, winners[i].team, winners[i].coach);
                    found = 1;
                }
            }
            break;
        case 4: // 按国家查询
            printf("请输入要查询的国家：");
            scanf("%s", keyword);
            for (i = 0; i < winner_count; i++) { 
                if (strstr(winners[i].country, keyword) != NULL) {
                    printf("%-12s %-20s %-30s %-10s %-30s %-15s\n", 
                           winners[i].year, winners[i].location, winners[i].university,
                           winners[i].country, winners[i].team, winners[i].coach);
                    found = 1;
                }
            }
            break;
        case 5: // 按队员查询
            printf("请输入要查询的队员姓名（部分即可）：");
            scanf("%s", keyword);
            for (i = 0; i < winner_count; i++) { 
                if (strstr(winners[i].team, keyword) != NULL) {
                    printf("%-12s %-20s %-30s %-10s %-30s %-15s\n", 
                           winners[i].year, winners[i].location, winners[i].university,
                           winners[i].country, winners[i].team, winners[i].coach);
                    found = 1;
                }
            }
            break;
        case 6: // 按教练查询
            printf("请输入要查询的教练姓名：");
            scanf("%s", keyword);
            for (i = 0; i < winner_count; i++) { 
                if (strstr(winners[i].coach, keyword) != NULL) {
                    printf("%-12s %-20s %-30s %-10s %-30s %-15s\n", 
                           winners[i].year, winners[i].location, winners[i].university,
                           winners[i].country, winners[i].team, winners[i].coach);
                    found = 1;
                }
            }
            break;
        default:
            printf("无效的选择！\n");
            break;
    }
    
    if (!found) {
        setColor(MY_COLOR_WARNING);
        printf("未找到匹配的获奖信息！\n");
        setColor(MY_COLOR_DEFAULT);
    }
    
    setColor(MY_COLOR_TITLE);
    printf("\n================================================================================================\n");
    setColor(MY_COLOR_PROMPT);
    printf("按任意键返回...\n");
    setColor(MY_COLOR_DEFAULT);
    getch();
}

//赛事介绍菜单
void comp_intro_menu() {
    int choice;
    
    load_winners(); 
    // 进入菜单自动加载获奖信息
    
    while (1) {
        clear();
        setColor(MY_COLOR_TITLE);
        printf("======================================== 赛事介绍管理 =========================================\n");
        setColor(MY_COLOR_MENU);
        printf("1. 查看赛事介绍\n");
        printf("2. 查看参赛规则\n");
        printf("3. 查看评分标准\n");
        printf("4. 查看赛事构成\n");
        printf("5. 查看历届获奖\n");
        printf("6. 查询历届获奖\n");
        printf("0. 返回上一级\n");
        setColor(MY_COLOR_TITLE);
        printf("================================================================================================\n");
        setColor(MY_COLOR_PROMPT);
        printf("请输入您的选择：");
        setColor(MY_COLOR_DEFAULT);
        
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                read_comp_intro();
                break;
            case 2:
                read_comp_rule();
                break;
            case 3:
                read_rating_standard();
                break;
            case 4:
                read_comp_structure();
                break;
            case 5:
                display_winners();
                break;
            case 6:
                search_winners();
                break;
            case 0:
                setColor(MY_COLOR_INFO);
                printf("返回系统主菜单...\n");
                setColor(MY_COLOR_DEFAULT);
                Sleep(500);
                return;
            default:
                setColor(MY_COLOR_ERROR);
                printf("请输入正确的选择！\n");
                setColor(MY_COLOR_DEFAULT);
                getch();
        }
    }
}

//主函数
int main(){
    // 初始化控制台句柄
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    loadusers();
    welcome();
    
    // 初始化试题和标准答案文件，将curriculum design文件夹中的.c文件与试题ID对应
    init_problems();
    init_answer_files();
    
    user_menu();
    return 0;
}

