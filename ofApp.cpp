#include "ofApp.h"

//--------------------------------------------------------------
void ofApp::setup() {

	ofSetFrameRate(25);
	ofSetWindowTitle("openframeworks");

	ofBackground(39);
	ofEnableBlendMode(ofBlendMode::OF_BLENDMODE_ADD);
}

//--------------------------------------------------------------
void ofApp::update() {


	this->mesh.clear();

	float deg_span = 3;
	ofColor color;
	for (float deg = 0; deg < 360; deg += deg_span * 5) {

		color.setHsb(ofMap(deg, 0, 360, 0, 255), 150, 255);
		for (int radius = 200; radius <= 300; radius += 100) {

			if (radius == 200) {

				auto noise_deg = ofMap(sin(ofGetFrameNum() * DEG_TO_RAD * 0.36), -1, 1, -1440, +1440);
				noise_deg = deg + noise_deg;

				this->mesh.addVertex(glm::vec3(radius * cos((noise_deg + deg_span * 0.5) * DEG_TO_RAD), radius * sin((noise_deg + deg_span * 0.5) * DEG_TO_RAD), 0));
				this->mesh.addVertex(glm::vec3(radius * cos((noise_deg - deg_span * 0.5) * DEG_TO_RAD), radius * sin((noise_deg - deg_span * 0.5) * DEG_TO_RAD), 0));

			}
			else {

				this->mesh.addVertex(glm::vec3(radius * cos((deg + deg_span * 0.5) * DEG_TO_RAD), radius * sin((deg + deg_span * 0.5) * DEG_TO_RAD), 0));
				this->mesh.addVertex(glm::vec3(radius * cos((deg - deg_span * 0.5) * DEG_TO_RAD), radius * sin((deg - deg_span * 0.5) * DEG_TO_RAD), 0));

				this->mesh.addIndex(this->mesh.getNumVertices() - 1); this->mesh.addIndex(this->mesh.getNumVertices() - 3); this->mesh.addIndex(this->mesh.getNumVertices() - 4);
				this->mesh.addIndex(this->mesh.getNumVertices() - 1); this->mesh.addIndex(this->mesh.getNumVertices() - 2); this->mesh.addIndex(this->mesh.getNumVertices() - 4);
			}

			this->mesh.addColor(color);
			this->mesh.addColor(color);
		}
	}
}

//--------------------------------------------------------------
void ofApp::draw() {

	ofTranslate(ofGetWindowSize() * 0.5);

	this->mesh.draw();

	/*
	int start = 250;
	if (ofGetFrameNum() > start) {

		ostringstream os;
		os << setw(4) << setfill('0') << ofGetFrameNum() - start;
		ofImage image;
		image.grabScreen(0, 0, ofGetWidth(), ofGetHeight());
		image.saveImage("image/cap/img_" + os.str() + ".jpg");
		if (ofGetFrameNum() - start >= 25 * 20) {

			std::exit(1);
		}
	}
	*/
}

//--------------------------------------------------------------
int main() {

	ofSetupOpenGL(720, 720, OF_WINDOW);
	ofRunApp(new ofApp());
}