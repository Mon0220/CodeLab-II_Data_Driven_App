#include "ofApp.h"
#include <cstdlib>

//--------------------------------------------------------------
void ofApp::setup() {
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
	} else {
		ofLogError() << "API Key not found.";
	}
}

//--------------------------------------------------------------
void ofApp::update() {
}

//--------------------------------------------------------------
void ofApp::draw() {
	ofSetColor(233, 211, 155);

	float titleWidth = titleFont.stringWidth("Country Facts");

	titleFont.drawString("Country Facts", (ofGetWidth() - titleWidth) / 2, 80);

	//Show the country screen if a card is selected or a country is found using the search bar
	if (selectedCountry >= 0 || showSearchResults) {

		//Country name
		ofSetColor(233, 211, 155);

		// Use the country name from the search bar
		string name = searchCountryName;

		//use the card's country name if a card is selected
		if (selectedCountry >= 0) {
			name = countryNames[selectedCountry];
		}

		float nameWidth = titleFont.stringWidth(name);

		titleFont.drawString(name,
			(ofGetWidth() - nameWidth) / 2, 350);

		//Draw the country information panel
		ofFill();
		ofSetColor(104, 156, 159, 65);
		ofDrawRectRounded(200, 380, 600, 230, 15);

		//Draw the gold border
		ofNoFill();
		ofSetColor(180, 160, 110);
		ofSetLineWidth(1);
		ofDrawRectRounded(200, 380, 600, 230, 15);
		ofFill();

		//Display country information retrieved from the API
		ofSetColor(233, 211, 155);

		searchFont.drawString("Capital: " + capital, 250, 420);
		searchFont.drawString("Population: " + population, 250, 470);
		searchFont.drawString("Currency: " + currency, 250, 520);
		searchFont.drawString("Region: " + region, 250, 570);

		//Country flag
		//Display the flag only when a country card is selected
		if (selectedCountry >= 0) {
		ofSetColor(255);

		float flagHeight = 150;
		float flagWidth = flagHeight * countryFlags[selectedCountry].getWidth() / countryFlags[selectedCountry].getHeight();

		countryFlags[selectedCountry].draw(
			(ofGetWidth() - flagWidth) / 2,
			150, flagWidth, flagHeight);
		}

		//Display the flag of the searched country
		if (showSearchResults) {
			if (searchCountryFlag.isAllocated()) {

					ofSetColor(255);
					float flagHeight = 150;
					float flagWidth = flagHeight * searchCountryFlag.getWidth() / searchCountryFlag.getHeight();
					searchCountryFlag.draw(
						(ofGetWidth() - flagWidth) / 2,
						150, flagWidth, flagHeight);
				}
		}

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
	ofSetColor(233, 211, 155);
	if (searchText.empty()) {
		searchFont.drawString("Search for a country....", 175, 152);
		
	} else {
		searchFont.drawString(searchText, 175, 152);
	}

	// Show the cursor when the search bar is active
	if (searchActive) {
		float cursorX = 175 + searchFont.stringWidth(searchText);
		ofSetColor(233, 211, 155);
		ofDrawLine(cursorX, 132, cursorX, 157);
	}

	//Search icon
	ofSetColor(233, 211, 155);
	ofSetLineWidth(2);

	ofNoFill();
	ofDrawCircle(815, 143, 9);
	ofFill();

	ofDrawLine(822, 150, 831, 159);

	ofSetLineWidth(1);

	//Display an error message if the search fails
	if (!errorMessage.empty()) {
		ofSetColor(255, 120, 120);
		countryFont.drawString(errorMessage, 150, 200);
	}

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
void ofApp::keyPressed(int key) {
	if (selectedCountry >= 0) {
		return;
	}

	if (!searchActive) {
		return;
	}

	//Search for a country when "Enter" is pressed
	if (key == OF_KEY_RETURN) {
		if (!searchText.empty()) {
			fetchCountryData(searchText);

			if (errorMessage.empty()) {
				searchCountryName = searchText;
				showSearchResults = true;
				searchActive = false;
			}
			ofLogNotice() << "Searching for:" << searchText;
		}
		return;
	}

	//Delete the last character
	if (key == OF_KEY_BACKSPACE) {
		if (!searchText.empty()) {
			searchText.pop_back();
		}
	}

	//Add letters and space
	else if (key >= 32 && key <= 126) {
		searchText += char(key);
	}
}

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
	if (button != OF_MOUSE_BUTTON_LEFT) {
		return;
	}
	// Activate the search bar
	if (selectedCountry == -1) {
		ofRectangle searchBar(150, 120, 700, 55);
		searchActive = searchBar.inside(x, y);
		ofLogNotice() << "Search bar active: " << searchActive;
	}

	//Search when the search icon is clicked
	if (selectedCountry == -1 && !showSearchResults) {

		ofRectangle searchIcon(795, 120, 55, 55);

		if (searchIcon.inside(x, y)) {
			if (!searchText.empty()) {
				keyPressed(OF_KEY_RETURN);
			}
			return;
		}

	}

	//Return to the home screen from a card or search result
	if (selectedCountry >= 0 || showSearchResults) {

		ofRectangle backButton(60, 120, 120, 45);

		if (backButton.inside(x, y)) {
			// Reset the selected country
			selectedCountry = -1;

			// Reset the search results
			showSearchResults = false;
			searchActive = false;
			searchText = "";
		}

		return; // Exit the function to avoid selecting a country while on the country screen
	}

	for (int i = 0; i < countryNames.size(); i++) {

		float cardX = 60 + (i % 3) * 300;
		float cardY = 220 + (i / 3) * 220;

		ofRectangle card(cardX, cardY, 280, 200);

		if (card.inside(x, y)) {

			//Retrieve country data from the API
			fetchCountryData(countryNames[i]);

			//Open the country screen only if the request is successful
			if (errorMessage.empty()) {
				selectedCountry = i;
			}

			ofLogNotice() << "Selected country: "
						  << countryNames[i];
		}
	}
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button) {
}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y) {
}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y) {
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

// Fetch country data from REST Countries API
void ofApp::fetchCountryData(string countryName) {

	// Clear previous country data
	capital = "";
	population = "";
	currency = "";
	region = "";
	errorMessage = "";

	// Retriev the API key from the windows enviroment variable
	const char * apiKey = std::getenv("REST_COUNTRIES_API_KEY");

	//Check if the API key is missing or empty
	if (apiKey == nullptr || apiKey[0] == '\0') {
		errorMessage = "API key not found.";
		return;
	}

	//Construct the API URL using the selected country name
	string url = "https://api.restcountries.com/countries/v5/names.common/"
		+ countryName;

	ofStringReplace(url, " ", "%20");

	ofLogNotice() << "Request URL: " << url;

	//Create HTTP request
	ofHttpRequest request(url, "countryRequest");
	request.headers["Authorization"] = string("Bearer ") + apiKey;

	//Send the HTTP request
	ofURLFileLoader loader;
	ofHttpResponse response = loader.handleRequest(request);

	//Log the HTTP status code
	ofLogNotice() << "HTTP Status" << response.status;

	//Check if the API request was successful
	if (response.status != 200) {
		errorMessage = "Unable to load country data.";
		return;
	}

	//Convert the API response to JSON
	ofJson jsonData = ofJson::parse(response.data.getText(), nullptr, false);
	ofLogNotice() << "JSON Data: " << jsonData.dump(4);

	// Check if the JSON is valid
	if (jsonData.is_discarded()) {
		errorMessage = "Invalid JSON data.";
		return;
	}

	// Check if the data exists
	if (!jsonData.contains("data")) {
		errorMessage = "No data found.";
		return;
	}

	// Check if the objects field exists
	if (!jsonData["data"].contains("objects")) {
		errorMessage = "No country data found.";
		return;
	}

	// Check if a country was found
	if (jsonData["data"]["objects"].empty()) {
		errorMessage = "Country not found.";
		return;
	}

	//Get the country data
	ofJson countryData = jsonData["data"]["objects"][0];

	//Get the capital city
	if (!countryData["capitals"].empty()) {
		capital = countryData["capitals"][0]["name"].get<string>();

	} else {
		capital = "N/A";
	}

	ofLogNotice() << "Capital: " << capital;

	//Get the population
	if (countryData.contains("population")) {
		population = countryData["population"].dump();

		//Add commas to make the poppulation number more readable
		for (int i = (int)population.length() - 3; i > 0; i -= 3) {
			population.insert(i, ",");
		}
	} else {
		population = "N/A";
	}

	//Get the currency
	if (!countryData["currencies"].empty()) {
		currency = countryData["currencies"][0]["name"].get<string>();
	} else {
		currency = "N/A";
	}

	//Get the region
	if (countryData.contains("region")) {
		region = countryData["region"].get<string>();
	} else {
		region = "N/A";
	}

	//Load the flag from the API
	searchCountryFlag.clear();

	if (countryData.contains("flag")) {
		if (countryData["flag"].contains("url_png")) {
			string flagUrl = countryData["flag"]["url_png"].get<string>();
			searchCountryFlag.load(flagUrl);
		}
	}
}
