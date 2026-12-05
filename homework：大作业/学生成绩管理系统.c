#include<stdio.h>
#include<windows.h>
#include<stdlib.h>
#include<string.h>
#include<stdbool.h>


void clearBuffer(){
	int c;
	while((c=getchar())!='\n'&&c!=EOF){
		
	}
}


typedef struct node{
	int id;//学号
	char name[50];//姓名
	char sex[10];//性别
	int ch,ma,en;//语数英
	int sum;//总分
	
	struct node *next;//指针域
}node;

node List;//链表	

//读取文件
int readFile(node *L);

//保存文件
int saveFile(node *L);

//主菜单界面
void welcome();
//增加学生信息

void printAddStuInfo();//界面
void insertStuInfo(node *L,node e);//功能

//删除学生信息
//界面
void printDeletdStuInfo(node *L);
//逻辑功能
void deleteStuInfo(node *pr);

//修改学生信息
void printFixStuInfo(node *L);



//查询学生信息
void printSearchStuInfo(node *L);
//按学号进行查找
node *searchStuInfoById(int id,node *L);
//按姓名进行查找
node *searchStuInfoByName(char name[],node *L);



//输出学生信息
void printStuInfo(node *L);

//排序比较规则
bool cmp(node a,node b){
	return a.sum>b.sum;
}

void stuScoreSort(node *L){
	
	for(node *p=L->next;p!=NULL;p=p->next){
		for(node *q=p;q!=NULL;q=q->next){
			if(!cmp(*p,*q)){
				//交换数据域
				node t=*p;
				*p=*q;
				*q=t;
				//处理指针域
				t.next=p->next;
				p->next=q->next;
				q->next=t.next;
			}
		}
	}
}

int findMaxScore(node *L,int mode){
	//mode 0:语文 1：数学 2：英语 3：总分
	node *p=L->next;
	if(p!=NULL){
		
		int maxs[4]={-1,-1,-1,-1};
		
	   while(p!=NULL){
	   	
		   if(p->ch>maxs[0])maxs[0]=p->ch;
		   
		   if(p->ma>maxs[1])maxs[1]=p->ma;
		   
		   if(p->en>maxs[2])maxs[2]=p->en;
		   
		   if(p->sum>maxs[3])maxs[3]=p->sum;
		   
		   p=p->next;
	   }
		return maxs[mode];
		
	}
	return -1;
}

//学号查重
bool idExists(int id,node *L){
	node *p=L->next;
	while(p!=NULL){
		if(p->id==id){
			return true;
		}
		p=p->next;
	}
	return false;
}\

//成绩统计
void showStatistics(node *L){
	system("cls");
	node *p=L->next;
	if(p==NULL){
		printf("暂无学生数据，无法统计！\n");
		system("pause");
		return;
	}
	
	int count=0;
	int sumCh=0,sumMa=0,sumEn=0;
	int passCh=0,passMa=0,passEn=0;
	int excellent = 0;
	
	while(p!=NULL){
		count++;
		sumCh+=p->ch;
		sumMa+=p->ma;
		sumEn+=p->en;
		
		if(p->ch>=60)passCh++;
		if(p->ma>=60)passMa++;
		if(p->en>=60)passEn++;
		
		if(p->ch>=90 && p->ma>=90 && p->en>=90){
			excellent++;
		}
		p=p->next;
	}
	
	printf("========== 成绩统计分析 ==========\n");
	printf("学生总人数: %d\n",count);
	printf("语文平均分: %.2f\n",(double)sumCh / count);
	printf("数学平均分: %.2f\n",(double)sumMa / count);
	printf("英语平均分: %.2f\n",(double)sumEn / count);
	printf("语文及格人数: %d\n",passCh);
	printf("数学及格人数: %d\n",passMa);
	printf("英语及格人数: %d\n",passEn);
	printf("三科优秀人数: %d\n",excellent);
	printf("==================================\n");
	system("pause");
}

//退出程序
void goodBye();


int main() {
	int choice = 0;
	readFile(&List);
	while(true){
		welcome();
			scanf("%d", &choice);
			switch (choice) {
				case 1://增加学生信息
				    printAddStuInfo();
					break;
				case 2://删除学生信息
				    printDeletdStuInfo(&List);
					break;
				case 3://修改学生信息
					printFixStuInfo(&List);
					break;
				case 4://查询学生信息
					printSearchStuInfo(&List);
					break;
				case 5://输出学生信息
					printStuInfo(&List);
					break;
				case 6://成绩统计分析
				    showStatistics(&List);
				    break;
				case 0://退出程序
		            goodBye();
					break;
	        }
	    printf("是否需要继续操作？(yes:1 / no:0 ): ");
	    scanf("%d",&choice);
	    if(choice==0){
			break;
		}
	}
	
	return 0;
}

//主菜单页面
void welcome() {
	system("cls");
	printf("**************************\n");
	printf("**   学生成绩管理系统   **\n");
	printf("**         作者：千秋   **\n");
	printf("**                      **\n");
	printf("**   增加学生信息  ---1 **\n");
	printf("**   删除学生信息  ---2 **\n");
	printf("**   修改学生信息  ---3 **\n");
	printf("**   查询学生信息  ---4 **\n");
	printf("**   输出学生信息  ---5 **\n");
	printf("**   成绩统计分析  ---6 **\n");
	printf("**   退出学生信息  ---0 **\n");

	printf("请输入对应的功能键 (数字) ：");
}

//增加学生信息
void printAddStuInfo(){
	//
	system("cls");
	node st;
	st.next=NULL;
	
	printf("请输入新增学生相关信息\n");
	
	clearBuffer();
	
	printf("学号：");
	scanf("%d",&st.id);
	
	if(idExists(st.id,&List)){
		printf("该学号已存在，添加失败！\n");
		system("pause");
		return;
	}
	
	clearBuffer();
	
	printf("姓名：");
	scanf("%s",st.name);
	printf("性别：");
	scanf("%s",st.sex);
	clearBuffer();
	printf("语文：");
	scanf("%d",&st.ch);
	printf("数学：");
	scanf("%d",&st.ma);
	printf("英语：");
	scanf("%d",&st.en);

	st.sum=st.ch+st.ma+st.en;
	
	clearBuffer();
	
	insertStuInfo(&List,st);
	
}

void insertStuInfo(node *L,node e){
	//头插法
	node *h=L;
	node *s=(node *)malloc(sizeof(node));
	*s=e;
	
	s->next=h->next;
	h->next=s;
	
	saveFile(L);
}

//删除学生信息
void printDeletdStuInfo(node *L){
	system("cls");
	int id;
    
	node *p;	
		
	printf("请输入要查找学生学号");
	scanf("%d",&id);
	clearBuffer();
	node *st=searchStuInfoById(id,L);
	p=st;
		
	if(st==NULL){
		printf("查无此人！");
		return;
	}
	
	st=st->next;
	printf("_________________________________________________________\n");
	printf("|学号\t|姓名\t|性别\t|语文\t|数学\t|英语\t|总分\t|\n");
	printf("_________________________________________________________\n");
	printf("%d|%s\t|%s\t|%d\t|%d\t|%d\t|%d\t|\n",st->id,st->name,st->sex,st->ch,st->ma,st->en,st->sum);
	printf("_________________________________________________________\n");
	
	deleteStuInfo(p);
	saveFile(L);	
	
}
//删除学生信息
void deleteStuInfo(node *pr){
	node *s=pr->next;
	
	pr->next=s->next;
	s->next=NULL;
	
	free(s);
	
}

//修改学生信息
void printFixStuInfo(node *L){
	system("cls");
	int id;
	int choice=-1;
	
	
	printf("请输入要查找学生学号");
	scanf("%d",&id);
	clearBuffer();
	node *st=searchStuInfoById(id,L);
	
	if(st==NULL){
		printf("查无此人！");
		return;
	}
	
	st=st->next;
	
	
	
	
	while(1){
		system("cls");
		printf("_________________________________________________________\n");
		printf("|学号\t|姓名\t|性别\t|语文\t|数学\t|英语\t|总分\t|\n");
		printf("_________________________________________________________\n");
		printf("%d|%s\t|%s\t|%d\t|%d\t|%d\t|%d\t|\n",st->id,st->name,st->sex,st->ch,st->ma,st->en,st->sum);
		printf("_________________________________________________________\n");			
		printf("修改姓名---- 1\n");
		printf("修改性别---- 2\n");
		printf("修改语文---- 3\n");
		printf("修改数学---- 4\n");
		printf("修改英语---- 5\n");
		
		printf("请输入要修改的信息：");
		scanf("%d",&choice);
		clearBuffer();
		
		switch(choice){
			case 1:
				printf("请输入姓名：");
				scanf("%s",st->name);
				break;
			case 2:
				printf("请输入性别：");
				scanf("%s",st->sex);
				break;
				
			case 3:
			    printf("请输入语文：");
				scanf("%d",&st->ch);
				break;
			case 4:
				printf("请输入数学：");
				scanf("%d",&st->ma);
				break;
			case 5:
				printf("请输入英语：");
				scanf("%d",&st->en);
				break;
		}
		st->sum=st->ch+st->ma+st->en;
		printf("是否继续修改学生信息？(y-1/n-0)\n");
		scanf("%d",&choice);
		clearBuffer();
		if(choice==0){
			break;
		}
	}
	
	printf("_________________________________________________________\n");
	printf("|学号\t|姓名\t|性别\t|语文\t|数学\t|英语\t|总分\t|\n");
	printf("_________________________________________________________\n");
	printf("%d|%s\t|%s\t|%d\t|%d\t|%d\t|%d\t|\n",st->id,st->name,st->sex,st->ch,st->ma,st->en,st->sum);
	printf("_________________________________________________________\n");		
	
	saveFile(L);
}

//查询学生信息
void printSearchStuInfo(node *L){
	system("cls");
	int choice=0;
	int id;
	char name[50];
	node *st;
    printf("按学号查询-----1\n");
    printf("按姓名查询-----2\n");
    printf("请输入查询方式：");
	scanf("%d",&choice);
	clearBuffer();
	
	if(choice == 1){
		printf("请输入要查询的学号：");
		scanf("%d",&id);
		clearBuffer();
		st=searchStuInfoById(id,L);
		
		if(st==NULL){
			printf("查无此人！\n");
		}else{
			st=st->next;
			printf("_________________________________________________________\n");
			printf("|学号\t|姓名\t|性别\t|语文\t|数学\t|英语\t|总分\t|\n");
			printf("_________________________________________________________\n");
			printf("%d|%s\t|%s\t|%d\t|%d\t|%d\t|%d\t|\n",st->id,st->name,st->sex,st->ch,st->ma,st->en,st->sum);
			printf("_________________________________________________________\n");
		}
	}else if(choice==2){
		printf("请输入要查询的姓名：");
				scanf("%s",name);
				clearBuffer();
				st=searchStuInfoByName(name,L);
				
				if(st==NULL){
					printf("查无此人！\n");
				}else{
					st=st->next;
					printf("_________________________________________________________\n");
					printf("|学号\t|姓名\t|性别\t|语文\t|数学\t|英语\t|总分\t|\n");
					printf("_________________________________________________________\n");
					printf("%d|%s\t|%s\t|%d\t|%d\t|%d\t|%d\t|\n",st->id,st->name,st->sex,st->ch,st->ma,st->en,st->sum);
					printf("_________________________________________________________\n");
				}
	}
}
//按学号进行查找
node * searchStuInfoById(int id,node *L){
	
	node *p=L;
	
	while(p->next!=NULL){
		
		if(p->next->id==id){
			return p;
		}
		
		p=p->next;
	}
	
	return NULL;
}
//按姓名进行查找
node * searchStuInfoByName(char name[],node *L){
	node *p=L;
		
	while(p->next!=NULL){
			
		if(strcmp(name,p->next->name)==0){
			return p;
		}
			
		p=p->next;
	}
		
	return NULL;
}



//输出学生信息
void printStuInfo(node *L){
	system("cls");
	
	//学生成绩从高到低排序
	stuScoreSort(L);
	
	
	node *p=L->next;
	printf("_________________________________________________________\n");
	printf("|学号\t|姓名\t|性别\t|语文\t|数学\t|英语\t|总分\t|\n");
	printf("_________________________________________________________\n");
	if(p!=NULL){
		
		while(p!=NULL){
			printf("%d|%s\t|%s\t|%d\t|%d\t|%d\t|%d\t|\n",p->id,p->name,p->sex,p->ch,p->ma,p->en,p->sum);
			printf("_________________________________________________________\n");
			p=p->next;
		}
	}
	
	printf("最高分：\n");
	printf("语文：%d\n",findMaxScore(L,0));
	
	printf("数学：%d\n",findMaxScore(L,1));
	printf("英语：%d\n",findMaxScore(L,2));
	printf("总分：%d\n",findMaxScore(L,3));
}


//退出程序
void goodBye(){
	system("cls");
	printf("欢迎下次使用~\n");
	exit(0);//结束程序
}


//文件输入
int readFile(node *L){
	FILE *fpr=fopen("studentInfo.txt","r");
	node st;
	node *s;
	node *t=L;
	
	if(fpr==NULL){
		return 0;
	}else{
		//fcanf()
		
		while(fscanf(fpr,"%d %s %s %d %d %d %d",&st.id,st.name,st.sex,&st.ch,&st.ma,&st.en,&st.sum)!=EOF){
			
			
			printf("%d %s %s %d %d %d %d\n",st.id,st.name,st.sex,st.ch,st.ma,st.en,st.sum);
			s=(node *)malloc(sizeof(node));
			
			*s=st;
			
			t->next=s;
			t=s;
			t->next=NULL;
			
		}
	}
	
	return 1;
}

//保存文件
int saveFile(node *L){
	FILE *fpw=fopen("studentInfo.txt","w");
	if(fpw==NULL) return 0;
	
	//fprintf(fpw,"xxx");
	node *p=L->next;
	
	while(p!=NULL){
		
		fprintf(fpw,"%d %s %s %d %d %d %d\n",p->id,p->name,p->sex,p->ch,p->ma,p->en,p->sum);
		p=p->next;
	}
	
	
	return 1;
}