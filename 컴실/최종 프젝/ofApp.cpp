/*

	ofxWinMenu basic example - ofApp.cpp

	Example of using ofxWinMenu addon to create a menu for a Microsoft Windows application.

	Copyright (C) 2016-2017 Lynn Jarvis.

	https://github.com/leadedge

	http://www.spout.zeal.co

	=========================================================================
	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU Lesser General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU Lesser General Public License for more details.

	You should have received a copy of the GNU Lesser General Public License
	along with this program.  If not, see <http://www.gnu.org/licenses/>.
	=========================================================================

	03.11.16 - minor comment cleanup
	21.02.17 - rebuild for OF 0.9.8

*/
#include "ofApp.h"
#include <iostream>
using namespace std;
//--------------------------------------------------------------
void ofApp::setup() {

	ofSetWindowTitle("Maze"); // 앱이름 maze로 설정
	ofSetFrameRate(15);
	ofBackground(255, 255, 255);//배경
	
	windowWidth = ofGetWidth();//현재 화면창 크기 저장
	windowHeight = ofGetHeight();

	isdfs = false;//초기 변수들 초기화
	isOpen = 0;
	
	ofSetWindowPosition((ofGetScreenWidth() - windowWidth) / 2, (ofGetScreenHeight() - windowHeight) / 2);//창 가운데에 두기

	
	myFont.loadFont("verdana.ttf", 12, true, true);//폰트 설정


	hWnd = WindowFromDC(wglGetCurrentDC());

	// Disable escape key exit so we can exit fullscreen with Escape (see keyPressed)
	ofSetEscapeQuitsApp(false);

	//
	// Create a menu using ofxWinMenu
	//

	// A new menu object with a pointer to this class
	menu = new ofxWinMenu(this, hWnd);

	//메뉴창 만들기
	menu->CreateMenuFunction(&ofApp::appMenuFunction);

	HMENU hMenu = menu->CreateWindowMenu();

	//File이라는 이름의 메뉴 만들기
	HMENU hPopup = menu->AddPopupMenu(hMenu, "File");

	//File에서 Open이라는 이름의 메뉴 만들기
	menu->AddPopupItem(hPopup, "Open", false, false); // Not checked and not auto-checked

	//File에서 Exit이라는 이름의 메뉴 만들기
	menu->AddPopupSeparator(hPopup);
	menu->AddPopupItem(hPopup, "Exit", false, false);

	//View라는 이름의 메뉴 만들기
	hPopup = menu->AddPopupMenu(hMenu, "View");

	bShowInfo = true;  // screen info display on
	menu->AddPopupItem(hPopup, "Play", false, false);//Play 만들기
	menu->AddPopupItem(hPopup, "Show DFS", false, false); //Show DFS 만들기
	bTopmost = false; // app is topmost
	menu->AddPopupItem(hPopup, "Show BFS"); //Show BFS 만들기
	bFullscreen = false; // not fullscreen yet
	menu->AddPopupItem(hPopup, "Full screen", false, false); //Full screen 만들기
	menu->AddPopupItem(hPopup, "Change root color", false, false);//Change root color 만들기
	menu->AddPopupItem(hPopup, "Change maze color", false, false);//Change maze color 만들기

	//Help하는 메뉴 만들기
	hPopup = menu->AddPopupMenu(hMenu, "Help");
	menu->AddPopupItem(hPopup, "About", false, false); //About 만들기

	menu->SetWindowMenu();//메뉴 윈도우에 추가하기

}


//
// Menu function
//
// This function is called by ofxWinMenu when an item is selected.
// The the title and state can be checked for required action.
// 
void ofApp::appMenuFunction(string title, bool bChecked) {

	ofFileDialogResult result;
	string filePath;
	size_t pos;

	//
	// File menu
	//
	if (title == "Open") {
		readFile();
	}
	if (title == "Exit") {
		freeMemory();
		ofExit(); // Quit the application
	}

	//
	// Window menu
	//
	if (title == "Play") {
		if (isOpen) {
			cout << "Move using W A S D\n";
			player->row = 1;
			player->col = 1;
			isplay = 1;
		}
		else
			cout << "you must open file first" << endl;

	}
	if (title == "Show DFS") {
		isplay = 0;
		isdfs = 0;
		isbfs = 0;
		int end_row, end_col;
		Root* ending = (Root*)malloc(sizeof(Root));
		cout << "Enter ending place(ending_col ending_row)(1~10)" << "\n";
		cin >> end_row >> end_col;
		while (!(end_row <= 10 && end_row > 0 && end_col >= 0 && end_col <= 10)) {
			cout << "Enter ending place(ending_col ending_row)(1~10)" << "\n";
			cin >> end_row >> end_col;
		}
		ending->row = 2*end_row-1;
		ending->col = 2*end_col-1;
		//bShowInfo = bChecked;  // Flag is used elsewhere in Draw()
		if (isOpen)
		{
			DFS(ending);
			bShowInfo = bChecked;
		}
		else
			cout << "you must open file first" << endl;

	}

	if (title == "Show BFS") {
		isplay = 0;
		isbfs = 0;
		isdfs = 0;
		int end_row, end_col;
		Root* ending = (Root*)malloc(sizeof(Root));//마지막 지점 올바르게 받을때까지 입력한후 저장
		cout << "Enter ending place(ending_col ending_row)(1~10)" << "\n";
		cin >> end_row >> end_col;
		while (!(end_row <= 10 && end_row > 0 && end_col >= 0 && end_col <= 10)) {
			cout << "Enter ending place(ending_col ending_row)(1~10)" << "\n";
			cin >> end_row >> end_col;
		}
		ending->row = 2*end_row-1;
		ending->col = 2*end_col-1;
		doTopmost(bChecked); // Use the checked value directly
		if (isOpen) {
			BFS(ending);//BFS 시작하기
			bShowInfo = bChecked;
		}
		else
			cout << "you must open file first" << endl;

	}

	if (title == "Full screen") {
		bFullscreen = !bFullscreen; // Not auto-checked and also used in the keyPressed function
		doFullScreen(bFullscreen); // But als take action immediately
	}
	if (title == "Change root color") {
		cout << "R G B(0~255)\n";//길의 RGB값 받기
		cin >> r >> g >> b;
	}
	if (title == "Change maze color") {
		cout << "R G B(0~255)\n";//미로 벽의 RGB 받기
		cin >> maze_r >> maze_g >> maze_b;
	}

	//
	// Help menu
	//
	if (title == "About") {
		ofSystemAlertDialog("ofxWinMenu\nbasic example\n\nhttp://spout.zeal.co");
	}

} // end appMenuFunction


//--------------------------------------------------------------
void ofApp::update() {

}


//--------------------------------------------------------------
void ofApp::draw() {

	char str[256];
	ofSetColor(maze_r,maze_g,maze_b);
	ofSetLineWidth(5);

	int cellSizeX = windowWidth / WIDTH;
	int cellSizeY = windowHeight / HEIGHT;
	int cellSize = min(cellSizeX, cellSizeY);  // 화면에 맞는 cellsize구하기


	for (int i = 0; i < HEIGHT; i++) {
		for (int j = 0; j < WIDTH; j++) {
			char temp = input[i][j];
			if (temp == '-' || temp == '|' || temp == '+') {//길이 아닐시 미로 벽으로 칠하기
				ofSetColor(maze_r, maze_g, maze_b);
			}
			else {//길인 경우 흰색으로 칠하기
				ofSetColor(255);
			}
			ofDrawRectangle(j * cellSize, i * cellSize, cellSize, cellSize);
		}
	}



	if (isdfs || isbfs)//dfs나 bfs가 실행된 경우
	{
		ofSetColor(200);
		ofSetLineWidth(5);
		if (isOpen)
			dfsdraw();//결과 화면에 그리기
		else
			cout << "You must open file first" << endl;
	}

	if (bShowInfo) {
		// Show keyboard duplicates of menu functions
		sprintf(str, " comsil project");
		myFont.drawString(str, 15, ofGetHeight() - 20);
	}

	if (isplay) {//현재 플레이어 위치를 빨간 원으로 표시하기
		ofSetColor(ofColor::red);
		ofDrawCircle(player->col * cellSize+ cellSize / 2, player->row * cellSize+ cellSize / 2, cellSize / 2);
	}

} // end Draw


void ofApp::doFullScreen(bool bFull)
{
	// Enter full screen
	if (bFull) {
		menu->RemoveWindowMenu();//불필요한 메뉴와 커서 지우고 화면 키우기
		ofHideCursor();
		ofSetFullscreen(true);
	}
	else {
		ofSetFullscreen(false);//지웠던 메뉴와 커서 복구 시키고 화면 가운데에 다시 뜨게 설정
		menu->SetWindowMenu();
		ofSetWindowShape(windowWidth, windowHeight + GetSystemMetrics(SM_CYMENU));
		ofSetWindowPosition((ofGetScreenWidth() - ofGetWidth()) / 2, (ofGetScreenHeight() - ofGetHeight()) / 2);
		ofShowCursor();
		if (bTopmost) doTopmost(true);
	}

} // end doFullScreen


void ofApp::doTopmost(bool bTop)
{
	if (bTop) {
		// get the current top window for return
		hWndForeground = GetForegroundWindow();
		// Set this window topmost
		SetWindowPos(hWnd, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
		ShowWindow(hWnd, SW_SHOW);
	}
	else {
		SetWindowPos(hWnd, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
		ShowWindow(hWnd, SW_SHOW);
		// Reset the window that was topmost before
		if (GetWindowLong(hWndForeground, GWL_EXSTYLE) & WS_EX_TOPMOST)
			SetWindowPos(hWndForeground, HWND_TOPMOST, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
		else
			SetWindowPos(hWndForeground, HWND_TOP, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE);
	}
} // end doTopmost


//--------------------------------------------------------------
void ofApp::keyPressed(int key) {

	// Escape key exit has been disabled but it can be checked here
	if (key == VK_ESCAPE) {
		// Disable fullscreen set, otherwise quit the application as usual
		if (bFullscreen) {
			bFullscreen = false;
			doFullScreen(false);
		}
		else {
			ofExit();
		}
	}

	// Remove or show screen info
	if (key == ' ') {
		bShowInfo = !bShowInfo;
		// Update the menu check mark because the item state has been changed here
		menu->SetPopupItem("Show DFS", bShowInfo);
	}

	if (key == 'f') {//전체 화면 전환
		bFullscreen = !bFullscreen;
		doFullScreen(bFullscreen);
	}
	if (isplay) {
		int next_row = 1, next_col = 1;
		if (key == 'W' || key == 'w') {//w키가 눌린 경우
			next_row = player->row - 1;
			next_col = player->col;
			if (input[next_row][next_col] == ' ') {//위쪽으로 움직일수 있는지 확인
				player->row = next_row;//player에 저장
				player->col = next_col;
			}
		}
		else if (key == 'a' || key == 'A') {
			next_row = player->row;
			next_col = player->col - 1;
			if (input[next_row][next_col] == ' ') {//왼쪽으로 움직일수 있는지 확인
				player->row = next_row;//player에 저장
				player->col = next_col;
			}
		}
		else if (key == 's' || key == 'S') {
			next_row = player->row + 1;
			next_col = player->col;
			if (input[next_row][next_col] == ' ') {//아래쪽으로 움직일수 있는지 확인
				player->row = next_row;//player에 저장
				player->col = next_col;
			}
		}
		else if (key == 'd' || key == 'D') {
			next_row = player->row;
			next_col = player->col + 1;
			if (input[next_row][next_col] == ' ') {//오른쪽로 움직일수 있는지 확인
				player->row = next_row;//player에 저장
				player->col = next_col;
			}
		}
		if (player->row == HEIGHT - 2 && player->col == WIDTH - 2) {//탈출
			cout << "Success\n";
			isplay = 0;
		}
	}

} // end keyPressed

//--------------------------------------------------------------
void ofApp::keyReleased(int key) {

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y) {

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button) {

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button) {

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button) {

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h) {//바뀐 화면크기 변수에 저장
	windowWidth = w;
	windowHeight = h;
}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg) {

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo) {

}
void ofApp::resetvisited() {//visited초기화
	for (int i = 0; i < HEIGHT; i++) {
		for (int j = 0; j < WIDTH; j++) {
			visited[i][j] = FALSE;
		}
	}
}
bool ofApp::readFile()
{
	//freeMemory();
	ofFileDialogResult openFileResult = ofSystemLoadDialog("Select .maz file");
	string filePath;
	size_t pos;
	// Check whether the user opened a file
	if (openFileResult.bSuccess) {
		ofLogVerbose("User selected a file");

		//We have a file, check it and process it
		string fileName = openFileResult.getName();
		/*fileName = "maze0.maz";*/
		printf("file name is %s\n", fileName);
		filePath = openFileResult.getPath();
		printf("Open\n");
		pos = filePath.find_last_of(".");
		if (pos != string::npos && pos != 0 && filePath.substr(pos + 1) == "maz") {

			ofFile file(fileName);

			if (!file.exists()) {
				cout << "Target file does not exists." << endl;
				return false;
			}
			else {
				cout << "We found the target file." << endl;
				isOpen = 1;
			}

			ofBuffer buffer(file);

			// Read file line by line
			int cnt = 0;
			vector<string> f;
			if (buffer.size()) {//미로 한줄한줄 벡터에 임시 저장하기
				for (auto line : buffer.getLines()) {
					f.push_back(line);
					cnt++;
				}
			}

			HEIGHT = cnt;//미로 크기 저장
			WIDTH = f.size();

			input = (char**)malloc(sizeof(char*) * HEIGHT);//input,visited할당하기
			visited = (int**)malloc(sizeof(int*) * HEIGHT);
			for (int i = 0; i < HEIGHT; i++) {
				input[i] = (char*)malloc(sizeof(char) * WIDTH);
				visited[i] = (int*)malloc(sizeof(int) * WIDTH);
			}
			for (int i = 0; i < HEIGHT; i++) {
				string st = f[i];
				for (int j = 0; j < WIDTH; j++) {
					input[i][j] = st[j];//벡터에 있던 내용 미로 input에 저장하기
					visited[i][j] = FALSE;//초기화
				}
			}

			root = (Root*)malloc(sizeof(Root));//초기 위치 할당 및 저장하기
			memset(root, 0, sizeof(Root));
			Root* temp = (Root*)malloc(sizeof(Root));
			Root* current;
			root->col = 1; root->row = 1;
			root->count = 0;

			visited[1][1] = TRUE;
			vector<Root*> road;
			road.push_back(root);

			while (true) {//dfs형식으로 길로 이어져있는 방들 child연결하기
				if (road.empty()) break;
				current = road.back();
				if (current->col >= 2 && (input[current->col - 1][current->row] == ' ') && !visited[current->col - 2][current->row]) {//왼쪽
					Root* temp = (Root*)malloc(sizeof(Root));
					memset(temp, 0, sizeof(Root));
					temp->col = current->col - 2;
					temp->row = current->row;
					current->child[(current->count)++] = temp;
					visited[current->col - 2][current->row] = TRUE;
					road.push_back(temp);

				}
				else if (current->row + 2 < WIDTH && (input[current->col][current->row + 1] == ' ') && !visited[current->col][current->row + 2]) {//아래
					Root* temp = (Root*)malloc(sizeof(Root));
					memset(temp, 0, sizeof(Root));
					temp->col = current->col;
					temp->row = current->row + 2;
					current->child[(current->count)++] = temp;
					visited[current->col][current->row + 2] = TRUE;
					road.push_back(temp);

				}
				else if (current->col + 2 < HEIGHT && (input[current->col + 1][current->row] == ' ') && !visited[current->col + 2][current->row]) {//오른쪽
					Root* temp = (Root*)malloc(sizeof(Root));
					memset(temp, 0, sizeof(Root));
					temp->col = current->col + 2;
					temp->row = current->row;
					current->child[(current->count)++] = temp;
					visited[current->col + 2][current->row] = TRUE;
					road.push_back(temp);
				}
				else if (current->row >= 2 && (input[current->col][current->row - 1] == ' ') && !visited[current->col][current->row - 2]) {//위쪽
					Root* temp = (Root*)malloc(sizeof(Root));
					memset(temp, 0, sizeof(Root));
					temp->col = current->col;
					temp->row = current->row - 2;
					current->child[(current->count)++] = temp;
					visited[current->col][current->row - 2] = TRUE;
					road.push_back(temp);
				}
				else {
					current->count = 0;
					road.pop_back();
				}
			}

			resetvisited();//위에서 사용한 visited 초기화


		}
		else {
			printf("  Needs a '.maz' extension\n");
			return false;
		}
	}
}
void ofApp::freeMemory() {//사용한 자료구조 초기화 하기

	for (int i = 0; i < HEIGHT; i++) {
		free(visited[i]);
		free(input[i]);
	}

	free(visited);
	free(input);

	road.clear();

}

bool ofApp::DFS(Root* end)//DFS탐색을 하는 함수
{
	ofSetColor(100);
	ofSetLineWidth(5);
	road.clear();//전에 저장되어있던 것들 초기화
	resetvisited();
	visited[1][1] = true;

	road.push_back(root);//처음 위치 넣기
	Root* current;

	while (road.size()) {
		current = road.back();//road의 마지막에 들어왔던 것 저장하기

		if (current->col == end->col && current->row == end->row) {//최종 길에 도착했을때
			isdfs = 1;
			return true;
		}

		if (current->count >= 3 || current->child[current->count] == nullptr) {//길이 막힌경우 백트레킹
			road.pop_back();
			current->count = 0;
			continue;
		}
		Root* tempchild = current->child[current->count];
		if (!visited[tempchild->row][tempchild->col]) {//가지 않았던 방일때
			visited[tempchild->row][tempchild->col] = TRUE;

			if (current->row == tempchild->row) {//지나간 방과 방 사이의 길 확인하고 바꾸기
				if (current->col == tempchild->col - 2) {
					visited[tempchild->row][tempchild->col - 1] = TRUE;
				}
				else if (current->col == tempchild->col + 2) {
					visited[tempchild->row][tempchild->col + 1] = TRUE;
				}
			}
			else {
				if (current->row == tempchild->row - 2) {
					visited[tempchild->row - 1][tempchild->col] = TRUE;
				}
				else if (current->row == tempchild->row + 2) {
					visited[tempchild->row + 1][tempchild->col] = TRUE;
				}
			}
			road.push_back(tempchild);//road에 넣기
			current->count++;//연결된 다음 방 확인하기 위해 1증가
		}
	}
	return 0;
}

bool ofApp::BFS(Root* end) {//BFS실행하기

	queue<Root*> q;
	q.push(root);//초기 위치 넣기

	road.clear();//전에 있던 배열들 초기화
	resetvisited();

	while (!q.empty()) {
		Root* current = q.front();//큐의 앞 요소 선택하기
	
		q.pop();//선택한 요소 빼기
		if (!visited[current->row][current->col]) {

			visited[current->row][current->col] = true;
			if (current->parent != nullptr) {//방과 방사이의 지나간 길 저장
				int mid_row = (current->row + current->parent->row) / 2;
				int mid_col = (current->col + current->parent->col) / 2;
				visited[mid_row][mid_col] = true;
			}
			road.push_back(current);
			if (current->col == end->col && current->row == end->row) {//길을 찾은 경우
				isbfs = 1;
				road.clear();//road초기화
				Root* path = current;
				while (path != nullptr) {//부모로 역으로 추적해서 최종길 road에 저장하기
					road.push_back(path);
					path = path->parent;
				}
				reverse(road.begin(), road.end());
				return true;
			}

			for (int i = 0; i < 3; i++) {
				if (current->child[i] != nullptr) {//연결된 모든 방 부모 연결하고 큐에 넣기
					current->child[i]->parent = current;
					q.push(current->child[i]);
				}
			}
		}

	}
	return 0;
}
void ofApp::dfsdraw()
{
	int cellSizeX = windowWidth / WIDTH;
	int cellSizeY = windowHeight / HEIGHT;
	int cellSize = min(cellSizeX, cellSizeY);  // 정사각형 유지

	visited[1][1] = TRUE;
	ofSetColor(ofColor::gray);
	ofSetLineWidth(10);
	for (int i = 0; i < HEIGHT; i++) {//깄었던 모든길 표시하기
		for (int j = 0; j < WIDTH; j++) {
			if (visited[i][j]) {
				ofDrawRectangle(i * cellSize, j * cellSize, cellSize, cellSize);
			}
		}
	}
	ofSetColor(r,g,b);//길 색깔로 지정
	for (int i = 0; i < road.size() - 1; i++) {//최종 길 표시하기
		int p1_row = road[i]->row * cellSize + cellSize/2;
		int p1_col = road[i]->col * cellSize + cellSize/2;
		int p2_row = road[i + 1]->row * cellSize + cellSize/2;
		int p2_col = road[i + 1]->col * cellSize + cellSize/2;

		ofDrawLine(p1_row, p1_col, p2_row, p2_col);
	}

}

void ofApp::bfsdraw() {
	int cellSizeX = windowWidth / WIDTH;
	int cellSizeY = windowHeight / HEIGHT;
	int cellSize = min(cellSizeX, cellSizeY);  // 정사각형 유지

	ofSetColor(ofColor::gray);//갔었던 길들 표시하기
	for (int i = 0; i < HEIGHT; i++) {
		for (int j = 0; j < WIDTH; j++) {
			if (visited[i][j]) {
				ofDrawRectangle(i * cellSize, j * cellSize, cellSize, cellSize);
			}
		}
	}


	ofSetColor(r,g,b);//길 색깔로 지정
	for (int i = 0; i < road.size() - 1; i++) {//최종길 표시하기
		int p1_row = road[i]->row * cellSize + cellSize/2;
		int p1_col = road[i]->col * cellSize + cellSize/2;
		int p2_row = road[i + 1]->row * cellSize + cellSize/2;
		int p2_col = road[i + 1]->col * cellSize + cellSize/2;

		ofDrawLine(p1_row, p1_col, p2_row, p2_col);
	}
}

