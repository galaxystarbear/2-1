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

	ofSetWindowTitle("Maze Example"); // Set the app name on the title bar
	ofSetFrameRate(15);
	ofBackground(255, 255, 255);
	// Get the window size for image loading
	windowWidth = ofGetWidth();
	windowHeight = ofGetHeight();
	isdfs = false;
	isOpen = 0;
	// Centre on the screen
	ofSetWindowPosition((ofGetScreenWidth() - windowWidth) / 2, (ofGetScreenHeight() - windowHeight) / 2);

	// Load a font rather than the default
	myFont.loadFont("verdana.ttf", 12, true, true);

	// Load an image for the example
	//myImage.loadImage("lighthouse.jpg");

	// Window handle used for topmost function
	hWnd = WindowFromDC(wglGetCurrentDC());

	// Disable escape key exit so we can exit fullscreen with Escape (see keyPressed)
	ofSetEscapeQuitsApp(false);

	//
	// Create a menu using ofxWinMenu
	//

	// A new menu object with a pointer to this class
	menu = new ofxWinMenu(this, hWnd);

	// Register an ofApp function that is called when a menu item is selected.
	// The function can be called anything but must exist. 
	// See the example "appMenuFunction".
	menu->CreateMenuFunction(&ofApp::appMenuFunction);

	// Create a window menu
	HMENU hMenu = menu->CreateWindowMenu();

	//
	// Create a "File" popup menu
	//
	HMENU hPopup = menu->AddPopupMenu(hMenu, "File");

	//
	// Add popup items to the File menu
	//

	// Open an maze file
	menu->AddPopupItem(hPopup, "Open", false, false); // Not checked and not auto-checked

	// Final File popup menu item is "Exit" - add a separator before it
	menu->AddPopupSeparator(hPopup);
	menu->AddPopupItem(hPopup, "Exit", false, false);

	//
	// View popup menu
	//
	hPopup = menu->AddPopupMenu(hMenu, "View");

	bShowInfo = true;  // screen info display on
	menu->AddPopupItem(hPopup, "Show DFS", false, false); // Checked
	bTopmost = false; // app is topmost
	menu->AddPopupItem(hPopup, "Show BFS"); // Not checked (default)
	bFullscreen = false; // not fullscreen yet
	menu->AddPopupItem(hPopup, "Full screen", false, false); // Not checked and not auto-check

	//
	// Help popup menu
	//
	hPopup = menu->AddPopupMenu(hMenu, "Help");
	menu->AddPopupItem(hPopup, "About", false, false); // No auto check

	// Set the menu to the window
	menu->SetWindowMenu();

} // end Setup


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
		ofExit(); // Quit the application
	}

	//
	// Window menu
	//
	if (title == "Show DFS") {
		//bShowInfo = bChecked;  // Flag is used elsewhere in Draw()
		if (isOpen)
		{
			DFS();
			bShowInfo = bChecked;
		}
		else
			cout << "you must open file first" << endl;

	}

	if (title == "Show BFS") {
		doTopmost(bChecked); // Use the checked value directly
		if (isOpen) {
			BFS();
			bShowInfo = bChecked;
		}
		else
			cout << "you must open file first" << endl;

	}

	if (title == "Full screen") {
		bFullscreen = !bFullscreen; // Not auto-checked and also used in the keyPressed function
		doFullScreen(bFullscreen); // But als take action immediately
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
	//ofBackground(0, 0, 0, 0);
	ofSetColor(100);
	ofSetLineWidth(5);
	int i, j;

	// TO DO : DRAW MAZE; 
	// 저장된 자료구조를 이용해 미로를 그린다.
	// add code here
	int cellSize = 20;

	for (int i = 0; i < HEIGHT; i++) {
		for (int j = 0; j < WIDTH; j++) {
			char temp = input[i][j];
			if (temp == '-' || temp == '|' || temp == '+') {
				ofSetColor(0); 
			}
			else {
				ofSetColor(255);
			}
			ofDrawRectangle(j * cellSize, i * cellSize, cellSize, cellSize);
		}
	}



	if (isdfs||isbfs)
	{
		ofSetColor(200);
		ofSetLineWidth(5);
		if (isOpen)
			dfsdraw();
		else
			cout << "You must open file first" << endl;
	}

	if (bShowInfo) {
		// Show keyboard duplicates of menu functions
		sprintf(str, " comsil project");
		myFont.drawString(str, 15, ofGetHeight() - 20);
	}

} // end Draw


void ofApp::doFullScreen(bool bFull)
{
	// Enter full screen
	if (bFull) {
		// Remove the menu but don't destroy it
		menu->RemoveWindowMenu();
		// hide the cursor
		ofHideCursor();
		// Set full screen
		ofSetFullscreen(true);
	}
	else {
		// return from full screen
		ofSetFullscreen(false);
		// Restore the menu
		menu->SetWindowMenu();
		// Restore the window size allowing for the menu
		ofSetWindowShape(windowWidth, windowHeight + GetSystemMetrics(SM_CYMENU));
		// Centre on the screen
		ofSetWindowPosition((ofGetScreenWidth() - ofGetWidth()) / 2, (ofGetScreenHeight() - ofGetHeight()) / 2);
		// Show the cursor again
		ofShowCursor();
		// Restore topmost state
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

	if (key == 'f') {
		bFullscreen = !bFullscreen;
		doFullScreen(bFullscreen);
		// Do not check this menu item
		// If there is no menu when you call the SetPopupItem function it will crash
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
void ofApp::windowResized(int w, int h) {

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg) {

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo) {

}
bool ofApp::readFile()
{
	freeMemory();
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

			// Input_flag is a variable for indication the type of input.
			// If input_flag is zero, then work of line input is progress.
			// If input_flag is one, then work of dot input is progress.
			int input_flag = 0;

			// Idx is a variable for index of array.
			int idx = 0;

			// Read file line by line
			int cnt = 0;
			vector<string> f;
			if (buffer.size()) {
				for (auto line : buffer.getLines()) {
					f.push_back(line);
					cnt++;
				}
			}

			HEIGHT = cnt;
			WIDTH = f.size();
			/*printf("%d %d\n", HEIGHT, WIDTH);*/

			input = (char**)malloc(sizeof(char*) * HEIGHT);
			visited = (int**)malloc(sizeof(int*) * HEIGHT);
			for (int i = 0; i < HEIGHT; i++) {
				input[i] = (char*)malloc(sizeof(char) * WIDTH);
				visited[i] = (int*)malloc(sizeof(int) * WIDTH);
			}
			for (int i = 0; i < HEIGHT; i++) {
				string st = f[i];
				for (int j = 0; j < WIDTH; j++) {
					input[i][j] = st[j];
					visited[i][j] = FALSE;
				}
			}

			root = (Root*)malloc(sizeof(Root));
			memset(root, 0, sizeof(Root));
			Root* temp = (Root*)malloc(sizeof(Root));
			Root* current;
			root->col = 1; root->row = 1;
			root->count = 0;
			visited[1][1] = TRUE;
			vector<Root*> road;
			road.push_back(root);

			while (true) {
				if (road.empty()) break;
				current = road.back();
				if (current->col>=2&&(input[current->col - 1][current->row] == ' ') && !visited[current->col - 2][current->row]) {//왼쪽
					Root* temp = (Root*)malloc(sizeof(Root));
					memset(temp, 0, sizeof(Root)); 
					temp->col = current->col - 2;
					temp->row = current->row;
					current->child[(current->count)++] = temp;
					visited[current->col - 2][current->row] = TRUE;
					road.push_back(temp);

				}
				else if (current->row+2<WIDTH&&(input[current->col][current->row + 1] == ' ') && !visited[current->col][current->row + 2]) {//아래
					Root* temp = (Root*)malloc(sizeof(Root));
					memset(temp, 0, sizeof(Root)); 
					temp->col = current->col;
					temp->row = current->row + 2;
					current->child[(current->count)++] = temp;
					visited[current->col][current->row + 2] = TRUE;
					road.push_back(temp);

				}
				else if (current->col+2<HEIGHT&&(input[current->col + 1][current->row] == ' ') && !visited[current->col + 2][current->row]) {//오른쪽
					Root* temp = (Root*)malloc(sizeof(Root));
					memset(temp, 0, sizeof(Root)); 
					temp->col = current->col + 2;
					temp->row = current->row;
					current->child[(current->count)++] = temp;
					visited[current->col + 2][current->row] = TRUE;
					road.push_back(temp);
				}
				else if (current->row>=2&&(input[current->col][current->row - 1] == ' ') && !visited[current->col][current->row - 2]) {//위쪽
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

			for (int i = 0; i < WIDTH; i++) {
				for (int j = 0; j < HEIGHT; j++) {
					visited[j][i] = false;
				}
			}

			// TO DO
			// .maz 파일을 input으로 받아서 적절히 자료구조에 넣는다

		}
		else {
			printf("  Needs a '.maz' extension\n");
			return false;
		}
	}
}
void ofApp::freeMemory() {

	//TO DO
	// malloc한 memory를 free해주는 함수
	for (int i = 0; i < HEIGHT; i++) {
		free(visited[i]);
		free(input[i]);
	}
	free(visited);
	free(input);
	isdfs = 0;
	isbfs = 0;
	while (!road.empty()) {
		road.pop_back();
	}

}

bool ofApp::DFS()//DFS탐색을 하는 함수
{
	//TO DO
	//DFS탐색을 하는 함수 ( 3주차)
	ofSetColor(100);
	ofSetLineWidth(5);
	road.clear();

	road.push_back(root);
	Root* current;

	while (road.size()) {
		current = road.back();
		
		if (current->col == WIDTH - 2 && current->row == HEIGHT - 2) {
			isdfs = 1;
			return true;
		}

		if (current->count >= 3|| current->child[current->count]==nullptr) {
			road.pop_back();
			continue;
		}
		Root* tempchild = current->child[current->count];
		if (!visited[tempchild->row][tempchild->col]) {
			visited[tempchild->row][tempchild->col] = TRUE;
			if (current->row == tempchild->row) {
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
			road.push_back(tempchild);
			current->count++;
		}
	}
	return 0;
}

bool ofApp::BFS() {
	queue<Root*> q;
	q.push(root);
	road.clear();

	while (!q.empty()) {
		Root* current = q.front();
		cout << current->row << " " << current->col << endl;
		q.pop();
		if (!visited[current->row][current->col]) {

			visited[current->row][current->col] = true;
			if (current->parent != nullptr) {
				int mid_row = (current->row + current->parent->row) / 2;
				int mid_col = (current->col + current->parent->col) / 2;
				visited[mid_row][mid_col] = true;
			}
			road.push_back(current);
			if (current->col == WIDTH - 2 && current->row == HEIGHT - 2) {
				isbfs = 1;
				road.clear();
				Root* path = current;
				while (path != nullptr) {
					road.push_back(path);
					path = path->parent;
				}
				reverse(road.begin(), road.end());
				return true;
			}

			for (int i = 0; i < 3; i++) {
				if (current->child[i] != nullptr) {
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
	//TO DO 
	//DFS를 수행한 결과를 그린다. (3주차 내용)
	visited[1][1] = TRUE;
	ofSetColor(ofColor::gray);
	ofSetLineWidth(10);
	for (int i = 0; i < HEIGHT; i++) {
		for (int j = 0; j < WIDTH; j++) {
			if (visited[i][j]) {
				ofDrawRectangle(i * 20, j * 20, 20, 20);
			}
		}
	}
	ofSetColor(ofColor::red);
	for (int i = 0; i < road.size()-1; i++) {
		int p1_row = road[i]->row*20+10;
		int p1_col = road[i]->col*20+10;
		int p2_row = road[i + 1]->row*20+10;
		int p2_col = road[i + 1]->col*20+10;

		ofDrawLine(p1_row, p1_col, p2_row, p2_col);
	}

	//for (int i = 0; i < road.size(); i++) {
	//	ofDrawRectangle(road[i]->row * 20, road[i]->col * 20, 20, 20);
	//}
}

void ofApp::bfsdraw() {
	ofSetColor(ofColor::gray);
	for (int i = 0; i < HEIGHT; i++) {
		for (int j = 0; j < WIDTH; j++) {
			if (visited[i][j]) {
				ofDrawRectangle(i * 20, j * 20, 20, 20);
			}
		}
	}


	ofSetColor(ofColor::red);
	for (int i = 0; i < road.size() - 1; i++) {
		int p1_row = road[i]->row * 20 + 10;
		int p1_col = road[i]->col * 20 + 10;
		int p2_row = road[i + 1]->row * 20 + 10;
		int p2_col = road[i + 1]->col * 20 + 10;

		ofDrawLine(p1_row, p1_col, p2_row, p2_col);
	}
}

