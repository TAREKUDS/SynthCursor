#include "ofApp.h"

void ofApp::setup() {
	ofBackground(20, 20, 20);
	currentWave = 0;
	
	// Setup sound stream: 2 output channels, 0 input channels, 44100 sample rate
	ofSoundStreamSettings settings;
	settings.setOutListener(this);
	settings.sampleRate = 44100;
	settings.numOutputChannels = 2;
	settings.bufferSize = 512;
	ofSoundStreamSetup(settings);
}

void ofApp::update() {
	// Map Mouse X to frequency (20Hz to 2000Hz)
	currentFreq = ofMap(mouseX, 0, ofGetWidth(), 20, 2000, true);
	
	// Map Mouse Y to volume (0.0 to 0.5)
	float vol = ofMap(mouseY, 0, ofGetHeight(), 0.5, 0.0, true);

	// Update the oscillators
	sine.setFrequency(currentFreq);
	sine.amplitude = vol;
	
	square.setFrequency(currentFreq);
	square.amplitude = vol;

	saw.setFrequency(currentFreq);
	saw.amplitude = vol;
}

void ofApp::draw() {
    float t = ofGetElapsedTimef();
    
    // --- Base color depends on wave type (1/2/3)
    float baseHue = 0;
    if (currentWave == 0) baseHue = 180; // Sine = cool blue
    if (currentWave == 1) baseHue = 30;  // Square = warm orange
    if (currentWave == 2) baseHue = 300; // Saw = purple/pink
    
    // Mouse influences brightness/saturation
    float sat = ofMap(ofGetMouseX(), 0, ofGetWidth(), 90, 255, true);
    float bri = ofMap(ofGetMouseY(), 0, ofGetHeight(), 255, 80, true);
    
    // Animate hue slightly over time
    float hue = fmod(baseHue + t * 25.0f, 255.0f);
    
    ofColor bg;
    bg.setHsb(hue, sat * 0.35f, bri * 0.20f);
    ofBackground(bg);
    
    // -------------------------------------------------------
    // WAVE SELECTOR BUTTONS  (bottom-left)
    // -------------------------------------------------------
    string waveNames[] = {"1  SINE", "2  SQUARE", "3  SAW"};
    int btnW = 110, btnH = 34, btnX = 20, btnY = ofGetHeight() - 60;
    int gap  = 10;

    for (int i = 0; i < 3; i++) {
        int  bx     = btnX + i * (btnW + gap);
        bool active = (currentWave == i);

        // Drop shadow
        ofSetColor(0, 0, 0, 80);
        ofFill();
        ofDrawRectRounded(bx + 3, btnY + 3, btnW, btnH, 6);

        // Button fill
        ofColor btnColor;
        if (active) btnColor.setHsb(hue, sat, 220);
        else        btnColor.setHsb(hue, sat * 0.3f, 55);
        ofSetColor(btnColor);
        ofFill();
        ofDrawRectRounded(bx, btnY, btnW, btnH, 6);

        // Button border
        ofColor borderCol;
        borderCol.setHsb(hue, sat, active ? 255 : 110);
        ofSetColor(borderCol);
        ofNoFill();
        ofSetLineWidth(active ? 2.0f : 1.0f);
        ofDrawRectRounded(bx, btnY, btnW, btnH, 6);
        ofSetLineWidth(1.0f);

        // Label
        ofSetColor(active ? ofColor(0, 0, 0, 220) : ofColor(170, 170, 170));
        ofDrawBitmapString(waveNames[i], bx + 14, btnY + 22);
    }

    // -------------------------------------------------------
    // INFO PANEL  (top-left, frosted dark card)
    // -------------------------------------------------------
    int panelX = 16, panelY = 14, panelW = 240, panelH = 80;

    ofSetColor(0, 0, 0, 130);
    ofFill();
    ofDrawRectRounded(panelX, panelY, panelW, panelH, 8);

    ofColor panelBorder;
    panelBorder.setHsb(hue, sat * 0.6f, 180);
    ofSetColor(panelBorder);
    ofNoFill();
    ofSetLineWidth(1.5f);
    ofDrawRectRounded(panelX, panelY, panelW, panelH, 8);
    ofSetLineWidth(1.0f);

    string fullNames[] = {"Sine Wave", "Square Wave", "Sawtooth Wave"};
    ofColor accent; accent.setHsb(hue, sat, 255);
    ofSetColor(accent);
    ofDrawBitmapString("WAVE:  " + fullNames[currentWave], panelX + 14, panelY + 26);

    float vol = ofMap(mouseY, 0, ofGetHeight(), 0.5f, 0.0f, true);
    ofSetColor(210, 210, 210);
    ofDrawBitmapString("FREQ:  " + ofToString(currentFreq, 1) + " Hz", panelX + 14, panelY + 46);
    ofDrawBitmapString("VOL:   " + ofToString((int)(vol * 200)) + " %",  panelX + 14, panelY + 66);

    // -------------------------------------------------------
    // FREQUENCY METER  (right side, pill style)
    // -------------------------------------------------------
    int   meterX      = ofGetWidth() - 36;
    int   meterTrackY = 50;
    int   meterTrackH = ofGetHeight() - 100;
    float meterH      = ofMap(currentFreq, 20, 2000, 0, meterTrackH, true);

    ofSetColor(0, 0, 0, 100);
    ofFill();
    ofDrawRectRounded(meterX, meterTrackY, 18, meterTrackH, 9);

    ofColor meterCol; meterCol.setHsb(hue, sat, 220);
    ofSetColor(meterCol);
    ofFill();
    ofDrawRectRounded(meterX, meterTrackY + (meterTrackH - meterH), 18, meterH, 9);

    ofSetColor(150, 150, 150, 100);
    ofNoFill();
    ofDrawRectRounded(meterX, meterTrackY, 18, meterTrackH, 9);

    ofSetColor(180, 180, 180);
    ofDrawBitmapString("FREQ", meterX - 3, meterTrackY - 10);
    
    // --- Mouse “orb” + trail
    ofVec2f m(ofGetMouseX(), ofGetMouseY());
    
    // Orb that orbits slightly
    float r = 12 + 6 * sin(t * 4);
    ofColor orb; orb.setHsb(hue, sat, 255);
    ofSetColor(orb);
    ofFill();
    ofDrawCircle(m.x + cos(t * 6) * 8, m.y + sin(t * 6) * 8, r);
    
    // Draw trail with fade
    for (int i = 0; i < (int)trail.size(); i++) {
        float a = ofMap(i, 0, trail.size()-1, 180, 0, true);
        ofColor c; c.setHsb(fmod(hue + i * 2, 255.0f), sat, 255);
        c.a = a;
        ofSetColor(c);
        ofDrawCircle(trail[i].x, trail[i].y, ofMap(i, 0, trail.size()-1, 10, 2, true));
    }
    
    // --- Wave visualizer (scrolling, themed)
    ofNoFill();
    ofColor waveCol; waveCol.setHsb(hue, sat * 0.7f, 255);
    ofSetColor(waveCol);
    ofSetLineWidth(2.0f);
    
    float speed = 0.8f;      // smaller = slower
    float freqVisual = 0.05f;
    float ampVisual  = 50.0f;
    
    ofBeginShape();
    for (int i = 0; i < ofGetWidth(); i++) {
        float x = i;
        float y = ofGetHeight() / 2;
        
        float phase = i * freqVisual + t * speed;
        
        if (currentWave == 0) {
            y += sin(phase) * ampVisual;
        }
        else if (currentWave == 1) {
            y += (sin(phase) > 0 ? ampVisual : -ampVisual);
        }
        else if (currentWave == 2) {
            float p = fmod(phase, TWO_PI) / TWO_PI;
            y += ((p * 2.0f) - 1.0f) * ampVisual;
        }
        
        ofVertex(x, y);
    }
    ofEndShape(false);
    ofSetLineWidth(1.0f);
}

void ofApp::mouseMoved(int x, int y) {
    trail.push_front(ofVec2f(x, y));
    if (trail.size() > maxTrail) {
        trail.pop_back();
    }
}

void ofApp::audioOut(ofSoundBuffer & buffer) {
	for (size_t i = 0; i < buffer.getNumFrames(); i++) {
		float sample = 0;

		if (currentWave == 0) {
			sample = sine.getSample();
			sine.updatePhase();
		} else if (currentWave == 1) {
			sample = square.getSample();
			square.updatePhase();
		} else if (currentWave == 2) {
			sample = saw.getSample();
			saw.updatePhase();
		}

		buffer[i * buffer.getNumChannels()] = sample;     // Left Speaker
		buffer[i * buffer.getNumChannels() + 1] = sample; // Right Speaker
	}
}

void ofApp::keyPressed(int key) {
	if (key == '1') currentWave = 0;
	if (key == '2') currentWave = 1;
	if (key == '3') currentWave = 2;
}
