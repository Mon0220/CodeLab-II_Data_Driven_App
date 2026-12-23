#include "ofApp.h"
#include <cstdlib>

//--------------------------------------------------------------
void ofApp::setup(){
	ofSetWindowTitle("Country Facts");
	ofSetFrameRate(60);
	ofBackground(11, 20, 34);

	//Load the font for the title 
	titleFont.load("fonts/LibreBaskerville-Bold.ttf", 36);

	//Load the font for the search bar
	searchFont.load("fonts/Montserrat-Regular.ttf", 24);
	

	//Country names
	countryNames = {
		"United Kingdom",
		"Italy",
		"Bulgaria",
		"Russia",
		"Japan",
		"India"
	};

     //Load country flag
				   countryFlags.resize(6); // Resize the vector to hold 6 flags
	countryFlags[0].load("flags/gb.png");
	countryFlags[1].load("flags/italy.png");
	countryFlags[2].load("flags/bg.png");
	countryFlags[3].load("flags/russia.png");
	countryFlags[4].load("flags/japan.png");
	countryFlags[5].load("flags/in.png");
	


	countryFont.load("fonts/Montserrat-Regular.ttf", 12);

	//Check if the API key is available
	const char * apiKey = std::getenv("REST_COUNTRIES_API_KEY");
	if (apiKey != nullptr && apiKey[0] != '\0') {
		ofLogNotice() << "API Key found successfully ";
	}
	else {
		ofLogError() << "API Key not found.";
	}
}

//--------------------------------------------------------------
void ofApp::update(){

}

//--------------------------------------------------------------
void ofApp::draw() {
	ofSetColor(233, 211, 155);

	float titleWidth = titleFont.stringWidth("Country Facts");

	titleFont.drawString("Country Facts", (ofGetWidth() - titleWidth) / 2, 80);

	

	//Selected country screen
	if (selectedCountry >= 0) {

		//Country name 
		ofSetColor(233, 211, 155);

		string name = countryNames[selectedCountry];
		float nameWidth = titleFont.stringWidth(name);

		titleFont.drawString(name,
			(ofGetWidth() - nameWidth) / 2, 350);
		//Country flag
		ofSetColor(255);

		float flagHeight = 150;
		float flagWidt = flagHeight *
			countryFlags[selectedCountry].getWidth() /
			countryFlags[selectedCountry].getHeight();

		countryFlags[selectedCountry].draw(
			(ofGetWidth() - flagWidt) / 2,
			150, flagWidt, flagHeight);

		//Back button
		ofSetColor(104, 156, 159, 65);
		ofDrawRectRounded(60, 120, 120, 45, 10);

		//Back button border
		ofNoFill();
		ofSetColor(180, 160, 110);
		ofDrawRectRounded(60, 120, 120, 45, 10);
		ofFill();

		//Back button text
		ofSetColor(233, 211, 155);
		countryFont.drawString("Back", 90, 148);

		return; // Exit the draw function to avoid drawing the country cards
		
	}

	//Search bar border
	ofNoFill();
	ofSetColor(67, 140, 139);
	ofDrawRectRounded(150, 120, 700, 55, 12);
	ofFill();

	//Search bar background
	ofSetColor(25, 59, 67);
	ofDrawRectRounded(150, 120, 700, 55, 12);

	//Search placeholder
	ofSetColor(177, 201, 204);
	searchFont.drawString("Search for a country...", 175, 152);

	//Search icon
	ofSetColor(233, 211, 155);
	ofSetLineWidth(2);

	ofNoFill();
	ofDrawCircle(815, 143, 9);
	ofFill();

	ofDrawLine(822, 150, 831, 159);

	ofSetLineWidth(1);

	// Draw country cards
	ofEnableAlphaBlending();

	for (int i = 0; i < countryNames.size(); i++) {

		float x = 60 + (i % 3) * 300;
		float y = 220 + (i / 3) * 220;

		// Check if the mouse is over the card
		ofRectangle card(x, y, 280, 200);

		bool isHovered = card.inside(ofGetMouseX(), ofGetMouseY());

		// Card background
		if (isHovered) {
			ofSetColor(104, 156, 159, 120);
		} else {
			ofSetColor(104, 156, 159, 65);
		}

		ofDrawRectRounded(x, y, 280, 200, 15);

		// Card border
		ofNoFill();
		ofSetColor(180, 160, 110);
		ofDrawRectRounded(x, y, 280, 200, 15);
		ofFill();

		// Country flag
		ofSetColor(255);

		if (countryFlags[i].isAllocated()) {
			float flagHeight = 90;
			float flagWidth = flagHeight * countryFlags[i].getWidth() / countryFlags[i].getHeight();

			countryFlags[i].draw(
				x + (280 - flagWidth) / 2,
				y + 30, flagWidth, flagHeight);
		}

		// Country name
		ofSetColor(233, 211, 155);

		float nameWidth = countryFont.stringWidth(countryNames[i]);

		countryFont.drawString(countryNames[i],
			x + (280 - nameWidth) / 2, y + 170);
	}
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){

}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){
	if (button != OF_MOUSE_BUTTON_LEFT) {
		return;
	}

	 //Return to the home screen
	if (selectedCountry >= 0) {

		ofRectangle backButton(60, 120, 120, 45);

		if (backButton.inside(x, y)) {
			selectedCountry = -1;

		}

		return; // Exit the function to avoid selecting a country while on the country screen
	}

		for (int i = 0; i < countryNames.size(); i++) {

			float cardX = 60 + (i % 3) * 300;
			float cardY = 220 + (i / 3) * 220;

			ofRectangle card(cardX, cardY, 280, 200);

			if (card.inside(x, y)) {
				selectedCountry = i;
				fetchCountryData(countryNames[i]);

				ofLogNotice() << "Selected country: "
					          << countryNames[i];
				
				
			}
		}
	

}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){

}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}

void ofApp::fetchCountryData(string countryName) {
	const char * apiKey = std::getenv("REST_COUNTRIES_API_KEY");

	if (apiKey == nullptr || apiKey[0] == '\0') {
		errorMessage = "API key not found.";
		return;
	}

	string url = "https://api.restcountries.com/countries/v5?q="
		+ countryName + "&limit=1";

	ofLogNotice() << "Request URL: " << url;

	ofHttpRequest request(url, "countryRequest");
	request.headers["Authorization"] = string("Bearer ") + apiKey;

	ofURLFileLoader loader;
	ofHttpResponse response = loader.handleRequest(request);

	ofLogNotice() << "HTTP Status" << response.status;

	if (response.status != 200) {
		ofLogNotice() << "Response: " << response.data.getText();
		
	}
}
