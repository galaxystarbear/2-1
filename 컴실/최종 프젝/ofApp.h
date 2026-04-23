/*

	ofxWinMenu basic example - ofApp.h

	Copyright (C) 2016-2017 Lynn Jarvis.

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
*/

#pragma once

#include "ofMain.h"
#include "ofxWinMenu.h" // Menu addon

class ofApp : public ofBaseApp {

public:
	typedef struct Root {
		int col, row;
		int count = 0;
		struct Root* child[3];
		struct Root* parent;
	} Root;

	Root* root;//탐색에 필요한 기반
	Root* player=(Root*)malloc(sizeof(Root));//현재 플레이어 위치

	vector<Root*> road;//탐색 최종 길 저장


	void setup();
	// 프로그램 실행 시 최초 한 번 호출되는 초기화 함수
    // 창 제목, 프레임 설정, 메뉴 구성, 기본 상태 변수 초기화
	void update();
	void draw();
	// 매 프레임마다 화면을 그리는 함수
    // 미로와 DFS/BFS 경로, 플레이어 위치 등을 시각적으로 표시함

	void keyPressed(int key);
	// 키보드를 눌렀을 때 호출됨
	// ESC로 전체화면 종료 또는 종료, 스페이스로 정보 표시 on/off
	// WASD로 플레이어 이동 처리

	void keyReleased(int key);
	void mouseMoved(int x, int y);
	void mouseDragged(int x, int y, int button);
	void mousePressed(int x, int y, int button);
	void mouseReleased(int x, int y, int button);
	void windowResized(int w, int h);
	// 창 크기가 변경될 때 호출됨
	// 내부 windowWidth, windowHeight 값을 갱신함
	void dragEvent(ofDragInfo dragInfo);
	void gotMessage(ofMessage msg);

	bool readFile();
	// .maz 파일을 선택하고 읽어서 input[][] 배열과 미로 구조 트리(Root)를 구성
    // DFS 기반으로 자식 노드(child[])를 연결하며 트리를 구성함
	void freeMemory();
	// 동적 할당된 메모리를 해제하는 함수
	// input, visited, road, player를 정리함

	void resetvisited();
	// visited[][] 배열을 FALSE로 초기화하는 함수
	// DFS, BFS, 사용자 이동 전에 반드시 호출해야 함
	bool DFS(Root* end);
	// DFS 탐색 수행 함수
	// root부터 주어진 end까지 DFS로 탐색하여 경로를 road[]에 저장함
	void dfsdraw();
	// DFS 탐색 결과를 화면에 시각적으로 그리는 함수
	// 방문한 경로는 회색 사각형, 실제 경로는 (r,g,b) 색상의 선으로 그림
	bool BFS(Root* end);
	// BFS 탐색 수행 함수
	// root부터 end까지 최단 경로를 찾아서 road[]에 역추적하여 저장함
	void bfsdraw();
	// BFS 탐색 결과를 화면에 시각적으로 그리는 함수
	// 방문한 경로는 회색 사각형, 실제 경로는 (r,g,b) 색상의 선으로 그림

	int HEIGHT;//미로의 높이
	int WIDTH;//미로의 너비
	char** input;//텍스트 파일의 모든 정보를 담는 이차원 배열
	int** visited;//방문여부를 저장
	int r=255, g=0, b=0;//길의 색깔
	int maze_r=100, maze_g=100, maze_b=100;//미로 벽의 색깔
	int isOpen; //파일이 열렸는지를 판단하는 변수. 0이면 안열렸고 1이면 열렸다.
	int isplay;//현재 수동 play모드인지 확인하는 변수
	// Menu
	ofxWinMenu* menu; // Menu object
	void appMenuFunction(string title, bool bChecked);
	// 메뉴에서 항목을 클릭했을 때 실행되는 함수
	// 각 메뉴 항목 이름에 따라 open, play, dfs/bfs 실행, 색상 변경 등의 기능 수행


	ofTrueTypeFont myFont;
	ofImage myImage;
	float windowWidth, windowHeight;
	HWND hWnd; // Application window
	HWND hWndForeground; // current foreground window


	bool bShowInfo;//밑에 글자 출력된지 확인하는 변수
	bool bFullscreen;//전체 화면인지 확인하는 변수
	bool bTopmost;//체크 표시
	bool isdfs;//dfs가 실행되었는지 확인하는 변수
	bool isbfs;//bfs가 실행되었는지 확인하는 변수
	
	void doFullScreen(bool bFull);
	// 전체화면 설정을 수행하는 함수
	// true이면 전체화면, false이면 창 모드로 복귀
	// 메뉴와 커서 처리도 같이 수행됨
	void doTopmost(bool bTop);
	// 현재 창을 최상위(topmost)로 설정하거나 해제하는 함수


};
