#pragma once

#include "ofMain.h"

class ofApp : public ofBaseApp{

	public:
	ofTrueTypeFont titleFont;
		ofTrueTypeFont searchFont;
	ofTrueTypeFont countryFont;

	  //Country names and flags
	 vector<string> countryNames;
	vector<ofImage> countryFlags;
	  // Selected country
	 int selectedCountry = -1;

	 //Country information from API
	 string capital;
	 string population;
	 string currency;
	 string region;
	 string searchText = "";
	 bool searchActive = false;
	 bool showSearchResults = false;
	 string searchCountryName = "";

	 //Store the flag of the search country
	 ofImage searchCountryFlag;

	 //API eror message
	 string errorMessage;

	 //Fetch country information
	 void fetchCountryData(string countryName);
	
		void setup();
		void update();
		void draw();

		void keyPressed(int key);
		void keyReleased(int key);
		void mouseMoved(int x, int y );
		void mouseDragged(int x, int y, int button);
		void mousePressed(int x, int y, int button);
		void mouseReleased(int x, int y, int button);
		void mouseEntered(int x, int y);
		void mouseExited(int x, int y);
		void windowResized(int w, int h);
		void dragEvent(ofDragInfo dragInfo);
		void gotMessage(ofMessage msg);
		
};
