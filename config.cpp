#include "config.h"

Config::Config() : startX(0), startY(0), scopeX(0), scopeY(0), canvasX(0), canvasY(0), letterSpace(0), interval(0), scaleLength(0) {
}

void Config::setStartX(int startX){ this->startX = startX;}
void Config::setStartY(int startY){ this->startY = startY;}
//the start point of the pen
void Config::setScopeX(int scopeX){ this->scopeX = scopeX;}
void Config::setScopeY(int scopeY){ this->scopeY = scopeY;}
//the range of time and voltage
void Config::setCanvasX(int canvasX){ this->canvasX = canvasX;}
void Config::setCanvasY(int canvasY){ this->canvasY = canvasY;}
//canvas size
void Config::setLetterSpace(int letterSpace){ this->letterSpace = letterSpace;}
//the space between number and axis
void Config::setInterval(int interval){ this->interval = interval;}
//how many letter will be display
void Config::setScaleLength(int scaleLength){ this->scaleLength = scaleLength;}
//the scale of line
int Config::getStartX() {return this->startX;}
int Config::getStartY(){return this->startY;}
int Config::getScopeX(){return this->scopeX;}
int Config::getScopeY(){return this->scopeY;}
int Config::getCanvasX(){return this->canvasX;}
int Config::getCanvasY(){return this->canvasY;}
int Config::getLetterSpace(){return this->letterSpace;}
int Config::getInterval(){return this->interval;}
int Config::getScaleLength(){return this->scaleLength;}
