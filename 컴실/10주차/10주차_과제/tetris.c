#define _XOPEN_SOURCE 200 
#include "tetris.h"

static struct sigaction act, oact;
int B,count;

int main(){
	int exit=0;

	initscr();
	noecho();
	keypad(stdscr, TRUE);	

	srand((unsigned int)time(NULL));

	while(!exit){
		clear();
		switch(menu()){
		case MENU_PLAY: play(); break;
		case MENU_RANK: rank(); break;
		case RECOMMAND: recommendedPlay(); break;
		case MENU_EXIT: exit=1; break;
		default: break;
		}
	}

	endwin();
	system("clear");
	return 0;
}

void InitTetris(){
	int i,j;

	for(j=0;j<HEIGHT;j++)
		for(i=0;i<WIDTH;i++)
			field[j][i]=0;

	nextBlock[0]=rand()%7;
	nextBlock[1]=rand()%7;
	nextBlock[2]=rand()%7;
	blockRotate=0;
	blockY=-1;
	blockX=WIDTH/2-2;
	score=0;	
	gameOver=0;
	timed_out=0;

	recRoot=malloc(sizeof(RecNode));
	recRoot->lv=0;
	recRoot->score=0;

	for(int i=0;i<HEIGHT;i++){
		for(int j=0;j<WIDTH;j++){
			recRoot->f[i][j]=field[i][j];
		}
	}
	
	modified_recommend(recRoot);

	DrawOutline();
	DrawField();
	DrawBlockWithFeatures(blockY,blockX,nextBlock[0],blockRotate);
	DrawNextBlock(nextBlock);
	PrintScore(score);
}



void DrawOutline(){	
	int i,j;
	/* 블럭이 떨어지는 공간의 태두리를 그린다.*/
	DrawBox(0,0,HEIGHT,WIDTH);

	/* next block을 보여주는 공간의 태두리를 그린다.*/
	move(2,WIDTH+10);
	printw("NEXT BLOCK");
	DrawBox(3,WIDTH+10,4,8);
	DrawBox(9,WIDTH+10,4,8);

	/* score를 보여주는 공간의 태두리를 그린다.*/
	move(15,WIDTH+10);
	printw("SCORE");
	DrawBox(16,WIDTH+10,1,8);
}

int GetCommand(){
	int command;
	command = wgetch(stdscr);
	switch(command){
	case KEY_UP:
		break;
	case KEY_DOWN:
		break;
	case KEY_LEFT:
		break;
	case KEY_RIGHT:
		break;
	case ' ':	/* space key*/
		/*fall block*/
		break;
	case 'q':
	case 'Q':
		command = QUIT;
		break;
	default:
		command = NOTHING;
		break;
	}
	return command;
}

int ProcessCommand(int command){
	int ret=1;
	int drawFlag=0;
	switch(command){
	case QUIT:
		ret = QUIT;
		break;
	case KEY_UP:
		if((drawFlag = CheckToMove(field,nextBlock[0],(blockRotate+1)%4,blockY,blockX)))
			blockRotate=(blockRotate+1)%4;
		break;
	case KEY_DOWN:
		if((drawFlag = CheckToMove(field,nextBlock[0],blockRotate,blockY+1,blockX)))
			blockY++;
		break;
	case KEY_RIGHT:
		if((drawFlag = CheckToMove(field,nextBlock[0],blockRotate,blockY,blockX+1)))
			blockX++;
		break;
	case KEY_LEFT:
		if((drawFlag = CheckToMove(field,nextBlock[0],blockRotate,blockY,blockX-1)))
			blockX--;
		break;
	default:
		break;
	}
	if(drawFlag) DrawChange(field,command,nextBlock[0],blockRotate,blockY,blockX);
	return ret;	
}

void DrawField(){
	int i,j;
	for(j=0;j<HEIGHT;j++){
		move(j+1,1);
		for(i=0;i<WIDTH;i++){
			if(field[j][i]==1){
				attron(A_REVERSE);
				printw(" ");
				attroff(A_REVERSE);
			}
			else printw(".");
		}
	}
}


void PrintScore(int score){
	move(17,WIDTH+11);
	printw("%8d",score);
}

void DrawNextBlock(int *nextBlock){
	int i, j;
	for( i = 0; i < 4; i++ ){
		move(4+i,WIDTH+13);
		for( j = 0; j < 4; j++ ){
			if( block[nextBlock[1]][0][i][j] == 1 ){
				attron(A_REVERSE);
				printw(" ");
				attroff(A_REVERSE);
			}
			else printw(" ");
		}
	}
	for( i = 0; i < 4; i++ ){
		move(10+i,WIDTH+13);
		for( j = 0; j < 4; j++ ){
			if( block[nextBlock[2]][0][i][j] == 1 ){
				attron(A_REVERSE);
				printw(" ");
				attroff(A_REVERSE);
			}
			else printw(" ");
		}
	}
}

void DrawBlock(int y, int x, int blockID,int blockRotate,char tile){
	int i,j;
	for(i=0;i<4;i++)
		for(j=0;j<4;j++){
			if(block[blockID][blockRotate][i][j]==1 && i+y>=0){
				move(i+y+1,j+x+1);
				attron(A_REVERSE);
				printw("%c",tile);
				attroff(A_REVERSE);
			}
		}

	move(HEIGHT,WIDTH+10);
}

void DrawBox(int y,int x, int height, int width){
	int i,j;
	move(y,x);
	addch(ACS_ULCORNER);
	for(i=0;i<width;i++)
		addch(ACS_HLINE);
	addch(ACS_URCORNER);
	for(j=0;j<height;j++){
		move(y+j+1,x);
		addch(ACS_VLINE);
		move(y+j+1,x+width+1);
		addch(ACS_VLINE);
	}
	move(y+j+1,x);
	addch(ACS_LLCORNER);
	for(i=0;i<width;i++)
		addch(ACS_HLINE);
	addch(ACS_LRCORNER);
}

void play(){
	int command;
	clear();
	act.sa_handler = BlockDown;
	sigaction(SIGALRM,&act,&oact);
	InitTetris();
	do{
		if(timed_out==0){
			alarm(1);
			timed_out=1;
		}

		command = GetCommand();
		if(ProcessCommand(command)==QUIT){
			alarm(0);
			DrawBox(HEIGHT/2-1,WIDTH/2-5,1,10);
			move(HEIGHT/2,WIDTH/2-4);
			printw("Good-bye!!");
			refresh();
			getch();

			return;
		}
	}while(!gameOver);

	alarm(0);
	getch();
	DrawBox(HEIGHT/2-1,WIDTH/2-5,1,10);
	move(HEIGHT/2,WIDTH/2-4);
	printw("GameOver!!");
	refresh();
	getch();
	newRank(score);
}

char menu(){
	printw("1. play\n");
	printw("2. rank\n");
	printw("3. recommended play\n");
	printw("4. exit\n");
	return wgetch(stdscr);
}

/////////////////////////첫주차 실습에서 구현해야 할 함수/////////////////////////

int CheckToMove(char f[HEIGHT][WIDTH],int currentBlock,int blockRotate, int blockY, int blockX){
	// user code
	for(int i=0;i<4;i++){
		for(int j=0;j<4;j++){
			if(block[currentBlock][blockRotate][i][j]==1){
				int newY=blockY+i;
				int newX=blockX+j;
				if(newY<0||newY>=HEIGHT||newX<0||newX>=WIDTH) return 0;
				if(f[newY][newX]==1) return 0;
			}
		}
	}
	return 1;
}

void DrawChange(char f[HEIGHT][WIDTH],int command,int currentBlock,int blockRotate, int blockY, int blockX){
	// user code


	//1. 이전 블록 정보를 찾는다. ProcessCommand의 switch문을 참조할 것
	//2. 이전 블록 정보를 지운다. DrawBlock함수 참조할 것.
	//3. 새로운 블록 정보를 그린다. 

	switch(command){
		case KEY_UP:
			if(blockRotate==0){
				blockRotate=3;
			}
			else blockRotate=(blockRotate-1);
			
			DrawBlock(blockY,blockX,currentBlock,blockRotate,'.');

			blockRotate=(blockRotate+1)%4;
			break;
		case KEY_RIGHT:
			DrawBlock(blockY,blockX-1,currentBlock,blockRotate,'.');
			break;
		case KEY_LEFT:
			DrawBlock(blockY,blockX+1,currentBlock,blockRotate,'.');
			break;
		case KEY_DOWN:
			DrawBlock(blockY-1,blockX,currentBlock,blockRotate,'.');
			break;
	}

	DrawField();

	DrawBlockWithFeatures(blockY,blockX,nextBlock[0],blockRotate);

	move(HEIGHT,WIDTH+10);
}

void BlockDown(int sig){
	// user code

	//강의자료 p26-27의 플로우차트를 참고한다.
	if(CheckToMove(field, nextBlock[0], blockRotate, blockY+1, blockX)){
		blockY++;
		DrawChange(field, KEY_DOWN, nextBlock[0], blockRotate, blockY, blockX);
	}
	else{
		if(blockY==-1){
			gameOver=1;
		}
		else{
			score+=AddBlockToField(field, nextBlock[0], blockRotate, blockY, blockX);
			score+=DeleteLine(field);

			nextBlock[0]=nextBlock[1];
			nextBlock[1]=nextBlock[2];
			nextBlock[2]=rand()%7;

			recRoot=malloc(sizeof(RecNode));
			recRoot->lv=0;
			recRoot->score=0;

			for(int i=0;i<HEIGHT;i++){
				for(int j=0;j<WIDTH;j++){
					recRoot->f[i][j]=field[i][j];
				}
			}
			
			recommend(recRoot);

			blockRotate=0;
			blockY=-1;
			blockX=WIDTH/2-2;

			DrawNextBlock(nextBlock);
			PrintScore(score);

			DrawField();
		}
	}

	timed_out=0;
}

int AddBlockToField(char f[HEIGHT][WIDTH],int currentBlock,int blockRotate, int blockY, int blockX){
	// user code

	//Block이 추가된 영역의 필드값을 바꾼다.
	int touched=0;
	for(int i=0;i<4;i++){
		for(int j=0;j<4;j++){
			if(block[currentBlock][blockRotate][i][j]==1){
				f[blockY + i][blockX + j]=1;
				if(f[blockY+i+1][blockX+j]==1||blockY+i+1==HEIGHT) touched++;
			}
		}
	}

	return touched*10;
}

int DeleteLine(char f[HEIGHT][WIDTH]){
	// user code

	//1. 필드를 탐색하여, 꽉 찬 구간이 있는지 탐색한다.
	//2. 꽉 찬 구간이 있으면 해당 구간을 지운다. 즉, 해당 구간으로 필드값을 한칸씩 내린다.
	int check=1;
	int count=0;
	for(int i=0;i<HEIGHT;i++){
		check=1;
		for(int j=0;j<WIDTH;j++){
			if(f[i][j]==0) {
				check=0;
				break;
			}
		}

		if(check){
			for(int j=0;j<WIDTH;j++){
				for(int index=i;index>0;index--){	
					f[index][j]=f[index-1][j];	
				}
				f[0][j]=0;
			}

			count++;
		}
	}

	return count*count*100;
}

///////////////////////////////////////////////////////////////////////////

void DrawShadow(int y, int x, int blockID,int blockRotate){
	// user code
	int i=0;
	while(CheckToMove(field,blockID,blockRotate,y+i,x)){
		i++;
	}
	DrawBlock(y+i-1,x,blockID,blockRotate,'/');
}

void DrawBlockWithFeatures(int y, int x, int blockID, int blockRotate){
	DrawShadow(y, x, blockID, blockRotate);
	DrawBlock(y, x, blockID, blockRotate, ' ');
	DrawRecommend(recommendY,recommendX,blockID,recommendR);
}

void createRankList(){
	// 목적: Input파일인 "rank.txt"에서 랭킹 정보를 읽어들임, 읽어들인 정보로 랭킹 목록 생성
	// 1. "rank.txt"열기
	// 2. 파일에서 랭킹정보 읽어오기
	// 3. LinkedList로 저장
	// 4. 파일 닫기
	FILE *fp;
	int i, j;
	Node *node;
	Node *last;
	head=NULL;
	last=NULL;
	int check=1;

	//1. 파일 열기
	fp = fopen("rank.txt", "r");

	// 2. 정보읽어오기
	/* int fscanf(FILE* stream, const char* format, ...);
	stream:데이터를 읽어올 스트림의 FILE 객체를 가리키는 파일포인터
	format: 형식지정자 등등
	변수의 주소: 포인터
	return: 성공할 경우, fscanf 함수는 읽어들인 데이터의 수를 리턴, 실패하면 EOF리턴 */
	// EOF(End Of File): 실제로 이 값은 -1을 나타냄, EOF가 나타날때까지 입력받아오는 if문
	if (fscanf(fp,"%d",&score_number) != EOF) {
		for(i=0;i<score_number;i++){
			node=(Node*)malloc(sizeof(Node));
			fscanf(fp, "%s %d",node->name,&node->myscore);
			node->next=NULL;
			if(head==NULL){
				head=node;
				last=node;
			}
			else{
				last->next=node;
				last=node;
			}

		}

	}
	else {
		clear();
		printw("No ranks\n");
		getch();
	}
	// 4. 파일닫기
	fclose(fp);
}


void rank(){
	//목적: rank 메뉴를 출력하고 점수 순으로 X부터~Y까지 출력함
	createRankList();
	//1. 문자열 초기화
	int X=1, Y=score_number, ch, i, j;
	clear();
	Node *temp=head;

	//2. printw()로 3개의 메뉴출력
	printw("1. list ranks from X to Y\n");
	printw("2. list ranks by a specific name\n");
	printw("3. delete a specific rank\n");


	//3. wgetch()를 사용하여 변수 ch에 입력받은 메뉴번호 저장
	ch=wgetch(stdscr);


	//4. 각 메뉴에 따라 입력받을 값을 변수에 저장
	//4-1. 메뉴1: X, Y를 입력받고 적절한 input인지 확인 후(X<=Y), X와 Y사이의 rank 출력
	if (ch == '1') {
		echo();
		printw("X: ");
		scanw("%d",&X);
		
		printw("Y: ");
		scanw("%d",&Y);

		noecho();
		

		printw("%19s| %6s\n","name        "," score");
		printw("------------------------------\n");
		if(X<=Y&&Y<=score_number&&X>=1){
			for(int count=1;count<=Y;count++){
				if(count>=X){
					printw("%-18s | %-6d\n",temp->name,temp->myscore);
				}
				temp=temp->next;
			}
		}
		else{
			printw("search failure: no rank in the list\n");
		}
	}

	//4-2. 메뉴2: 문자열을 받아 저장된 이름과 비교하고 이름에 해당하는 리스트를 출력
	else if ( ch == '2') {
		char str[NAMELEN+1];
		int check = 0;
		echo();
		printw("input the name: ");
		scanw("%s",str);
		noecho();
		printw("%19s| %6s\n","name        "," score");
		printw("------------------------------\n");
		Node* temp=head;
		for(;temp->next!=NULL;temp=temp->next){
			if(!strcmp(str,temp->name)){
				printw("%-18s | %-6d\n",temp->name,temp->myscore);
				check=1;
			}
		}
		if(!check){
			printw("search failure: no name in the list\n");
		}


	}

	//4-3. 메뉴3: rank번호를 입력받아 리스트에서 삭제
	else if ( ch == '3') {
		int num;
		echo();
		printw("input the rank: ");
		scanw("%d",&num);
		noecho();
		Node* temp=head;
		if(num<1||num>score_number){
			printw("search failure: the rank not in the list\n");
			getch();
			return;
		}
		else if(num==1){
			free(temp);
			head=head->next;
		}
		else if(num==score_number){
			while(temp->next->next!=NULL){
				temp=temp->next;
			}
			Node* prev=temp;
			temp=temp->next;
			prev->next=NULL;
			free(temp);
		}
		else{
			Node* prev=head;
			for(int i=1;i<num;i++){
				prev=temp;
				temp=temp->next;
			}
			prev->next=temp->next;
			free(temp);
		}
		printw("result: the rank deleted\n");
		writeRankFile();

	}
	getch();

}


void writeRankFile(){
	//목적: 추가된 랭킹 정보가 있으면 새로운 정보를 "rank.txt"에 쓰고 없으면 종료
	int sn, i;
	//1. "rank.txt" 연다
	FILE *fp = fopen("rank.txt", "w");
	Node *a=head;
	sn=0;

	//2. 랭킹 정보들의 수를 "rank.txt"에 기록
	while(a!=NULL){
		sn++;
		a=a->next;
	}
	fprintf(fp,"%d\n",sn);

	//3. 탐색할 노드가 더 있는지 체크하고 있으면 다음 노드로 이동, 없으면 종료
	if ( sn == score_number ) return;
	else {
		a=head;
		while(a!=NULL){
			fprintf(fp,"%s %d\n",a->name,a->myscore);
			a=a->next;
		}
	}
	
	
	fclose(fp);
}

void newRank(int score){
	// 목적: GameOver시 호출되어 사용자 이름을 입력받고 score와 함께 리스트의 적절한 위치에 저장
	char str[NAMELEN+1];
	int check=1;

	clear();
	//1. 사용자 이름을 입력받음
	echo();
	printw("your name: ");
	scanw("%s",str);
	noecho();

	//2. 새로운 노드를 생성해 이름과 점수를 저장, score_number가
	Node* node=(Node*)malloc(sizeof(Node));
	node->myscore=score;
	strcpy(node->name,str);
	head=NULL;
	createRankList();

	Node* prev=NULL;
	Node* temp=NULL;
	if(head==NULL){
		node->next=NULL;
		head=node;
	}
	else{
		if(head->myscore<node->myscore){//처음에 들어간 경우
			node->next=head;
			head=node;
		}
		else{
			for(temp=head;temp->next!=NULL;temp=temp->next){
				if(temp->myscore<node->myscore){//중간에 들어간 경우
					prev->next=node;
					node->next=temp;
					writeRankFile();
					return;
				}
				prev=temp;
			}
			node->next=NULL;//마지막인 경우
			temp->next=node;
		}
	}
	writeRankFile();
}

void DrawRecommend(int y, int x, int blockID,int blockRotate){
	// user code
	DrawBlock(y,x,blockID,blockRotate,'R');
}

int recommend(RecNode *root){
	int max=0; // 미리 보이는 블럭의 추천 배치까지 고려했을 때 얻을 수 있는 최대 점수

	// user code
	int count=0;

	for(int rotate=0;rotate<4;rotate++){
		for(int blockX=-3;blockX<WIDTH;blockX++){
			if(!CheckToMove(root->f,nextBlock[root->lv],rotate,0,blockX)) continue;


			RecNode* child=malloc(sizeof(RecNode));
			memset(child,0,sizeof(RecNode));
			root->c[count]=child;

			for(int i=0;i<HEIGHT;i++){
				for(int j=0;j<WIDTH;j++){
					child->f[i][j]=root->f[i][j];
				}
			}

			//blockX마다 내려갈수 있는 위치 저장

			child->lv=root->lv+1;
			child->score=0;

			int blockY=0;
			while(CheckToMove(child->f,nextBlock[root->lv],rotate,blockY+1,blockX)){
				blockY++;
			}

			//블록쌓고 지우기
			child->score+=AddBlockToField(child->f,nextBlock[root->lv],rotate,blockY,blockX);
			child->score+=DeleteLine(child->f);

			if(child->lv<BLOCK_NUM) {
				child->score+= recommend(child);
			}

			if(max<child->score){
				max=child->score;
				if(root->lv==0){
					recommendX=blockX;
					recommendY=blockY;
					recommendR=rotate;
				}
			}
			count++;
		}
	}

	for(int i=0;i<count;i++){
		free(root->c[i]);
	}
	if(root==NULL){
		gameOver=1;
	}

	return max;
}


int modified_recommend(RecNode *root){
	int max=0; // 미리 보이는 블럭의 추천 배치까지 고려했을 때 얻을 수 있는 최대 점수

	// user code
	int count=0;

	for(int rotate=0;rotate<4;rotate++){
		for(int blockX=-3;blockX<WIDTH;blockX++){
			if(!CheckToMove(root->f,nextBlock[root->lv],rotate,0,blockX)) continue;


			RecNode* child=malloc(sizeof(RecNode));
			memset(child,0,sizeof(RecNode));
			root->c[count]=child;

			for(int i=0;i<HEIGHT;i++){
				for(int j=0;j<WIDTH;j++){
					child->f[i][j]=root->f[i][j];
				}
			}

			//blockX마다 내려갈수 있는 위치 저장

			child->lv=root->lv+1;
			child->score=0;

			int blockY=0;
			while(CheckToMove(child->f,nextBlock[root->lv],rotate,blockY+1,blockX)){
				blockY++;
			}

			//블록쌓고 지우기
			child->score+=AddBlockToField(child->f,nextBlock[root->lv],rotate,blockY,blockX);
			child->score+=DeleteLine(child->f);

			if(child->score+(BLOCK_NUM-child->lv)*1680<max){
				free(child);
				count--;
				continue;
			}

			if(child->lv<BLOCK_NUM) {
				child->score+= recommend(child);
			}

			if(max<child->score){
				max=child->score;
				if(root->lv==0){
					recommendX=blockX;
					recommendY=blockY;
					recommendR=rotate;
				}
			}
			count++;
		}
	}

	for(int i=0;i<count;i++){
		free(root->c[i]);
	}
	if(root==NULL){
		gameOver=1;
	}

	return max;
}

void recommendedPlay(){
	// user code
	int command;
	clear();
	act.sa_handler = BlockDown;
	sigaction(SIGALRM,&act,&oact);

	int i,j;

	for(j=0;j<HEIGHT;j++)
		for(i=0;i<WIDTH;i++)
			field[j][i]=0;

	nextBlock[0]=rand()%7;
	nextBlock[1]=rand()%7;
	nextBlock[2]=rand()%7;
	blockRotate=0;
	blockY=-1;
	blockX=WIDTH/2-2;
	score=0;	
	gameOver=0;
	timed_out=0;

	recRoot=malloc(sizeof(RecNode));
	recRoot->lv=0;
	recRoot->score=0;

	for(int i=0;i<HEIGHT;i++){
		for(int j=0;j<WIDTH;j++){
			recRoot->f[i][j]=field[i][j];
		}
	}
	

	DrawField();
	DrawNextBlock(nextBlock);
	DrawOutline();
	PrintScore(score);

	do{
		if(timed_out==0){
			alarm(1);
			timed_out=1;
		}


		recRoot=malloc(sizeof(RecNode));
		recRoot->lv=0;
		recRoot->score=0;

		for(int i=0;i<HEIGHT;i++){
			for(int j=0;j<WIDTH;j++){
				recRoot->f[i][j]=field[i][j];
			}
		}

	
		modified_recommend(recRoot);
		free(recRoot);

		blockX=recommendX;
		blockY=recommendY;
		blockRotate=recommendR;

		if(!CheckToMove(field,nextBlock[0],blockRotate,blockY,blockX)){
			gameOver=1;
			break;
		}
		
		//DrawChange(field,-1,nextBlock[0],blockRotate,blockY,blockX);
		DrawBlock(blockY,blockX,nextBlock[0],blockRotate,'/');
		//DrawBlock(0,0,nextBlock[1],0,' ');
		if(!gameOver){
			command=GetCommand();
			if(command==QUIT){
				alarm(0);
				DrawBox(HEIGHT/2-1,WIDTH/2-5,1,10);
				move(HEIGHT/2,WIDTH/2-4);
				printw("Good-bye!!");
				refresh();
				getch();

				return;
			}
		}
		//BlockDown;
	}while(!gameOver);

	alarm(0);
	getch();
	DrawBox(HEIGHT/2-1,WIDTH/2-5,1,10);
	move(HEIGHT/2,WIDTH/2-4);
	printw("GameOver!!");
	refresh();
	getch();
	
}
