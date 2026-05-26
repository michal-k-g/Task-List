#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>

#include <cstdlib>
#include <iostream>
#include <algorithm>
#include <time.h>
#include <fstream>
#include <vector>

#include "scrollBar.h"
#include "textBox.h"
#include "Useful Functions.h"

using namespace sf;
using namespace std;


// --== Task Class ==--
class Task {
public:
	
	// constructor
	Task (string nazwa, int rok, int miesiac, int dzien, int godzina, int minuta, string jakiStatus) {
		name = nazwa;
		year = rok;
		month = miesiac;
		day = dzien;
		hour = godzina;
		minute = minuta;
		
		sellected = false;
		statusColor = Color (180, 180, 180);
		boxColor = Color (180, 180, 180);
		
		// setting the task status
		if (jakiStatus == "Untouched") status = 0;
		else if (jakiStatus == "Started") status = 1;
		else if (jakiStatus == "Finished") status = 2;
		else status = -1;
	}
	
	// variables
	string name;
	int status;
	int year, month, day, hour, minute;
	bool sellected;
	Color statusColor, boxColor;
};




// general variables
VideoMode smallWindow (1024, 768);
VideoMode desktopWindow = VideoMode::getDesktopMode();
VideoMode *chosenVideoMode = &smallWindow;


RenderWindow *okno = new RenderWindow (*chosenVideoMode, "The Ultiate Omega Task List Of Doom", Style::None);

fstream f ("list.txt", ios::in);

vector <Task> taskList;

// --== draw variables ==-- 
Sprite cross, plusS, home;
Texture crossT, plusT, homeT;
Sprite menuS[4];
Texture menuT[4];

Color menuC[4] = {Color (180, 180, 180), Color (180, 180, 180), Color (180, 180, 180), Color (180, 180, 180)};

Font font;
Text title ("Home", font), testDisplay;
Text menu[4];
Text taskName, taskDate;

RectangleShape topBar, crossBG, leftBar, leftIconBar, bottomBar;


// funcs
void prepareTextures ();
void drawWindow (int &menuNumber, int &taskAmount, bool &LPM);
void mouseActions (bool &isWindowOpen, bool &LPM, bool &PPM, int &menuNumber);
void saveAll ();

void taskListUpdate (int &taskAmount);
void drawNewMenu ();
void drawHomeMenu (int &taskAmount, bool &LPM);
void drawCallendarMenu ();
void drawSettingsMenu ();





// -----===== Int Main =====-----
int main () {
	
	
	// --== Some variables ==--
    Event zdazenie;
    
    bool killProcess = false;
    bool isConsoleOpen = false;
    bool isWindowOpen = true;
    bool LPM = false;
    bool PPM = false;
    
    int menuNumber = 1;
    int taskAmount;
    int closedWindowPosition [2];
	
	
	
	// --== Running some prep functions ==--
    srand(time(NULL));
    prepareTextures();
    taskListUpdate (taskAmount);
    okno -> setFramerateLimit (60);
	okno -> setVerticalSyncEnabled (true);
	


    // -----===== programe loop =====-----
    while (!killProcess) {


        // --== if there is an event ==--
        if (okno -> isOpen()) {
        	while (okno -> pollEvent(zdazenie)) {
	
	            // ---=== closing window ===---
	            if (!isWindowOpen)  {
	            	closedWindowPosition [0] = okno -> getPosition().x;
	            	closedWindowPosition [1] = okno -> getPosition().y;
	            	okno -> close();
	            	saveAll();
				}
	        }
		}
		
		
		
		// --== Handling mouse actions ==--
		if (okno -> isOpen()) {
			mouseActions(isWindowOpen, LPM, PPM, menuNumber);
		}
		
		
		
		// --== killing the programe process ==--
		if (Keyboard::isKeyPressed (Keyboard::Escape)) {
			saveAll ();
			killProcess = true;
		}
		
		
		// --== opening a new RenderWindow ==--
		if (Keyboard::isKeyPressed (Keyboard::LShift) && Keyboard::isKeyPressed (Keyboard::N) && Keyboard::isKeyPressed (Keyboard::W) && !okno -> isOpen()) {
			RenderWindow *window = new RenderWindow (*chosenVideoMode, "The Ultiate Omega Task List Of Doom", Style::None);
			okno = window;
			
		    okno -> setFramerateLimit (60);
		    okno -> setVerticalSyncEnabled (true);
		    okno -> setPosition (Vector2i (closedWindowPosition[0], closedWindowPosition[1]));
		    
		    isWindowOpen = true;
		    
		    taskListUpdate(taskAmount);
		}
	        
		



        // ---=== drawing ===---
        if (okno -> isOpen()) {
        	okno -> clear(Color (25, 25, 25));
        	
        	drawWindow(menuNumber, taskAmount, LPM);
        	
        	
        	// controling whether the mouse was pressed in previous iteration
        	if (Mouse::isButtonPressed (Mouse::Left)) LPM = true;
			else LPM = false;
			
			if (Mouse::isButtonPressed (Mouse::Right)) PPM = true;
			else PPM = false;
	        
	        
	        
	        okno -> display();
		}
	    
    }
}


void prepareTextures () {
	
	// --== all the drawable objects' specifics ==--
	
	topBar.setSize (Vector2f (okno -> getSize().x, 50));
	topBar.setPosition (0, 0);
	topBar.setFillColor (Color (15, 15, 15));
	
	leftBar.setSize (Vector2f (180, okno -> getSize().y));
	leftBar.setPosition (-110, 0);
	leftBar.setFillColor (Color (0, 0, 0));
	leftBar.setOutlineColor (Color (100, 100, 100));
	leftBar.setOutlineThickness (1);
	
	leftIconBar.setSize (Vector2f (70, okno -> getSize().y));
	leftIconBar.setPosition (0, 0);
	leftIconBar.setFillColor (Color (0, 0, 0));
	
	bottomBar.setSize (Vector2f (okno -> getSize().x - 70, 150));
	bottomBar.setPosition (70, okno -> getSize().y - 150);
	bottomBar.setFillColor (Color (0, 0, 0));
	bottomBar.setOutlineColor (Color (100, 100, 100));
	bottomBar.setOutlineThickness (1);
	
	crossBG.setSize (Vector2f (50, 50));
	crossBG.setPosition (okno -> getSize().x - 50, 0);
	
	crossT.loadFromFile ("pics/cross.png");
	cross.setTexture (crossT);
	cross.setPosition (crossBG.getPosition());
	
	menuT[0].loadFromFile ("pics/plus.png");
	menuS[0].setTexture (menuT[0]);
	menuS[0].setPosition (10, 10);
	
	menuT[1].loadFromFile ("pics/home.png");
	menuS[1].setTexture (menuT[1]);
	menuS[1].setPosition (10, 80);
	
	menuT[2].loadFromFile ("pics/calen.png");
	menuS[2].setTexture (menuT[2]);
	menuS[2].setPosition (10, 150);
	
	menuT[3].loadFromFile ("pics/wheel.png");
	menuS[3].setTexture (menuT[3]);
	menuS[3].setPosition (10, 220);
	
	font.loadFromFile ("ebrima.ttf");
	
	title.setFont (font);
	title.setCharacterSize (25);
	title.setFillColor (Color::White);
	title.setPosition (85, 10);
	
	menu[0].setFont (font);
	menu[0].setCharacterSize (25);
	menu[0].setPosition (-95, 20);
	menu[0].setStyle (Text::Bold);
	menu[0].setString ("New Task");
	
	menu[1].setFont (font);
	menu[1].setCharacterSize (25);
	menu[1].setPosition (-95, 90);
	menu[1].setStyle (Text::Bold);
	menu[1].setString ("Home");
	
	menu[2].setFont (font);
	menu[2].setCharacterSize (25);
	menu[2].setPosition (-95, 160);
	menu[2].setStyle (Text::Bold);
	menu[2].setString ("Callendar");
	
	menu[3].setFont (font);
	menu[3].setCharacterSize (25);
	menu[3].setPosition (-95, 230);
	menu[3].setStyle (Text::Bold);
	menu[3].setString ("Settings");
}


void taskListUpdate (int &taskAmount) {
	
	taskName.setFont (font);
	taskDate.setFont (font);
	taskName.setCharacterSize (20);
	taskDate.setCharacterSize (15);
	taskName.setFillColor (Color::White);
	taskDate.setFillColor (Color::White);
	taskName.setStyle (Text::Bold);
	
	
	
	f >> taskAmount;
	
	string a, b, p;
	int c, d, e, g, h;
	
	getline (f, a);
	
	for (int i = 0; i < taskAmount; i++) {
		getline (f, a, '{');
		f >> g >> h >> e >> d >> c >> b;
		getline (f, p);
		getline (f, p);
		
		taskList.emplace_back (a, c, d, e, g, h, b);
	}
}


void drawWindow (int &menuNumber, int &taskAmount, bool &LPM) {
	int mouseX = Mouse::getPosition().x - okno -> getPosition().x;
	int mouseY = Mouse::getPosition().y - okno -> getPosition().y;
	
	
	
	if (okno -> getSize().x - 50 <= mouseX && mouseX <= okno -> getSize().x && 0 <= mouseY && mouseY <= 50) {
		crossBG.setFillColor (Color (230, 0, 0));
	}
	
	else {
		crossBG.setFillColor (Color (15, 15, 15));
	}
	
	
	
	// controlling the side bar texts
	for (int i = 0; i < 4; i++) {
		if ((0 <= mouseX && mouseX <= leftBar.getPosition().x + 180 && 10 + (i * 70) <= mouseY && mouseY <= 10 + ((i + 1) * 70)) || menuNumber == i) {
			if (menuC[i] != Color (250, 250, 250)) {
				menuC[i].r += 10;
				menuC[i].g += 10;
				menuC[i].b += 10;
			}
			
			menuS[i].setColor (menuC[i]);
			menu[i].setFillColor (menuC[i]);
		}
		
		else {
			if (menuC[i] != Color (180, 180, 180)) {
				menuC[i].r -= 10;
				menuC[i].g -= 10;
				menuC[i].b -= 10;
			}
			
			menuS[i].setColor (menuC[i]);
			menu[i].setFillColor (menuC[i]);
		}
	}
	
	
	
	// controling the sliding bar 
	if (0 <= mouseX && mouseX <= leftBar.getPosition().x + 180 && 0 <= mouseY && mouseY <= okno -> getSize().y) {
		
		if (leftBar.getPosition().x != 70) {
			leftBar.move (20, 0);
			
			for (int i = 0; i < 4; i++) menu[i].move (20, 0);
		}	
	}
	
	
	else if (leftBar.getPosition().x != -110) {
		
		leftBar.move (-20, 0);
		
		for (int i = 0; i < 4; i++) menu[i].move (-20, 0);
	}
	
	
		
	if (menuNumber == 0) ;
	else if (menuNumber == 1) drawHomeMenu(taskAmount, LPM);
	else if (menuNumber == 2) ;
	else if (menuNumber == 3) ;
	
	okno -> draw (topBar);
	okno -> draw (title);
	okno -> draw (testDisplay);
	
	okno -> draw (crossBG);
	okno -> draw (cross);
	
	okno -> draw (leftBar);
	for (int i = 0; i < 4; i++) {
		okno -> draw (menu[i]);
	}
	
	okno -> draw (leftIconBar);
	for (int i = 0; i < 4; i++) {
		okno -> draw (menuS[i]);
	}
}


void drawHomeMenu (int &taskAmount, bool &LPM) {
	int mouseX = Mouse::getPosition().x - okno -> getPosition().x;
	int mouseY = Mouse::getPosition().y - okno -> getPosition().y;
	
	int radius;
	
	
	RectangleShape homeBGR;
	homeBGR.setSize (Vector2f (okno -> getSize().x - 70, 100));
	
	for (int i = 0; i < taskAmount; i++) {
		if (i % 2 == 0) homeBGR.setFillColor (Color (40, 40, 40));
		else homeBGR.setFillColor (Color (50, 50, 50));
		
		homeBGR.setPosition (70, i * 100 + 50);
		okno -> draw (homeBGR);
		
		taskName.setPosition (180, 70 + (i * 100));
		taskName.setString (taskList[i].name);
		okno -> draw (taskName);
		
		taskDate.setPosition (180, 105 + (i * 100));
		string a = "Deadline:  " + to_string (taskList[i].day) + '.' + to_string (taskList[i].month) + '.' + to_string (taskList[i].year) + "   " + to_string (taskList[i].hour) + ':';
		if (taskList[i].minute < 10) a += '0';
		a += to_string (taskList[i].minute);
		taskDate.setString (a);
		okno -> draw (taskDate);
	}
	
	
	// CircleShape status actions
	CircleShape statusCircle, statusCircleInside;
	
	statusCircle.setFillColor (Color (0, 0, 0, 0));
	statusCircle.setOutlineThickness (5);
	statusCircle.setRadius (30);
	statusCircle.setOrigin (30, 30);
	
	statusCircleInside.setRadius (25);
	statusCircleInside.setOrigin (25, 25);
	
	
	
	// controling the color of outline
	for (int i = 0; i < taskAmount; i++) {
		statusCircle.setPosition (120, 100 + (i * 100));
		statusCircleInside.setPosition (statusCircle.getPosition());
		
		radius = ((mouseX - statusCircle.getPosition().x) * (mouseX - statusCircle.getPosition().x)) + ((mouseY - statusCircle.getPosition().y) * (mouseY - statusCircle.getPosition().y));
		
		if (radius <= 1225 && !(0 <= mouseX && mouseX <= leftBar.getPosition().x + 180)) {
			if (taskList[i].statusColor != Color (250, 250, 250)) {
				taskList[i].statusColor.r += 10;
				taskList[i].statusColor.g += 10;
				taskList[i].statusColor.b += 10;
			}
			
			
			// changing task status
			if (Mouse::isButtonPressed (Mouse::Left) && !LPM) {
				taskList[i].status++;
				if (taskList[i].status == 3) taskList[i].status = 0;
			}
			
			
		}
		
		else {
			if (taskList[i].statusColor != Color (180, 180, 180)) {
				taskList[i].statusColor.r -= 10;
				taskList[i].statusColor.g -= 10;
				taskList[i].statusColor.b -= 10;
			}
		}
		
		statusCircle.setOutlineColor (taskList[i].statusColor);
		okno -> draw(statusCircle);
		
		// setting statusCircle color
		if (taskList[i].status == 0) statusCircleInside.setFillColor (Color (0, 0, 0, 0));
		if (taskList[i].status == 1) statusCircleInside.setFillColor (Color (255, 255, 0));
		if (taskList[i].status == 2) statusCircleInside.setFillColor (Color (0, 255, 0));
		
		okno -> draw (statusCircleInside);
	}
	
	
	
	
	// Sprite sellectedBox actions
	RectangleShape selectionBox;
	
	Sprite selectionCross = cross;
	
	selectionBox.setSize (Vector2f (44, 44));
	selectionBox.setOutlineThickness (3);
	selectionBox.setFillColor (Color (0, 0, 0, 0));
	selectionBox.setOrigin (-3, -3);
	
	
	
	// contoling the box color
	for (int i = 0; i < taskAmount; i++) {
		selectionBox.setPosition (okno -> getSize().x - 75, 75 + (i * 100));
		
		if (selectionBox.getPosition().x <= mouseX && mouseX <= selectionBox.getPosition().x + 50 && selectionBox.getPosition().y <= mouseY && mouseY <= selectionBox.getPosition().y + 50) {
			if (taskList[i].boxColor != Color (250, 250, 250)) {
				taskList[i].boxColor.r += 10;
				taskList[i].boxColor.g += 10;
				taskList[i].boxColor.b += 10;
			}
			
			// handling the selection
			if (Mouse::isButtonPressed (Mouse::Left) && !LPM) {
				taskList[i].sellected = !taskList[i].sellected;
			}
		}
		
		else {
			if (taskList[i].boxColor != Color (180, 180, 180)) {
				taskList[i].boxColor.r -= 10;
				taskList[i].boxColor.g -= 10;
				taskList[i].boxColor.b -= 10;
			}
		}
		
		selectionBox.setOutlineColor (taskList[i].boxColor);
		if (!taskList[i].sellected) okno -> draw (selectionBox);
		
		if (taskList[i].sellected) {
			selectionCross.setPosition (selectionBox.getPosition());
			okno -> draw (selectionCross);
		}
	}
	
	
	
	okno -> draw (bottomBar);
}


void drawNewMenu () {
	Text jakaNazwa, czasT [5];
	textBox jakaNazwaB, czasB [5];
	
	jakaNazwa.setFont (font);
	
	for (int i = 0; i < 5; i++) {
		czasT[i].setFont (font);
	}
}


void mouseActions (bool &isWindowOpen, bool &LPM, bool &PPM, int &menuNumber) {
	int mouseX = Mouse::getPosition().x - okno -> getPosition().x;
	int mouseY = Mouse::getPosition().y - okno -> getPosition().y;
	
	static int titleBarCatchX, titleBarCatchY;
	static bool isWindowMoved = false;
	
	
	
	// closing the window
	if (okno -> getSize().x - 50 <= mouseX && mouseX <= okno -> getSize().x && 0 <= mouseY && mouseY <= 50 && Mouse::isButtonPressed (Mouse::Left) && !LPM)
		isWindowOpen = false;
	
	
	// Moving the title bar
	if (250 <= mouseX && mouseX <= okno -> getSize().x - 50 && 0 <= mouseY && mouseY <= 50 && Mouse::isButtonPressed (Mouse::Left) && !LPM) {
		
		titleBarCatchX = Mouse::getPosition().x - okno -> getPosition().x;
		titleBarCatchY = Mouse::getPosition().y - okno -> getPosition().y;
		
		isWindowMoved = true;
	}
	
	if (isWindowMoved && !Mouse::isButtonPressed (Mouse::Left)) isWindowMoved = false;
	
	if (isWindowMoved) okno -> setPosition (Vector2i (Mouse::getPosition().x - titleBarCatchX, Mouse::getPosition().y - titleBarCatchY));
	
	
	// changing menu
	for (int i = 0; i < 4; i++) {
		if (0 <= mouseX && mouseX <= leftBar.getPosition().x + 180 && 10 + (i * 70) <= mouseY && mouseY <= 10 + ((i + 1) * 70) && Mouse::isButtonPressed (Mouse::Left) && !LPM) {
			menuNumber = i;
		} 
	}
	
	
	// setting menu title
	if (menuNumber == 0) title.setString ("New Task");
	if (menuNumber == 1) title.setString ("Home");
	if (menuNumber == 2) title.setString ("Callendar");
	if (menuNumber == 3) title.setString ("Settings");
}


void saveAll () {
	ofstream g ("list.txt");
	
	g << taskList.size() << "\n";
	for (int i = 0; i < taskList.size(); i++) {
		g << taskList[i].name << "{\n";
		g << taskList[i].hour << " " << taskList[i].minute << " " << taskList[i].day << " " << taskList[i].month << " " << taskList[i].year << "\n";
		
		if (taskList[i].status == 0) g << "Untouched\n";
		else if (taskList[i].status == 1)  g << "Started\n";
		else if (taskList[i].status == 2)  g << "Finished\n";
		
		g << "}\n";
	}
	
	g.close();
}




