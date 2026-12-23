#ifndef CONFIG_H
#define CONFIG_H


class Config
{
    // start x y is the point where begins to draw
    // scope x y is the data ranges
    // cnavas x y is the ranges of drawing
    // letterSpace is the space left for letter to display
    // interval represents how many cut you wnat on the axis
    // scalelength represents how long the scale is.
private:
   int startX;
   int startY;
   int scopeX;
   int scopeY;
   int canvasX;
   int canvasY;
   int letterSpace;
   int interval;
   int scaleLength;
public:
   Config();
   void setStartX(int startX);
   void setStartY(int startY);
   void setScopeX(int scopeX);
   void setScopeY(int scopeY);
   void setCanvasX(int canvasX);
   void setCanvasY(int canvasY);
   void setLetterSpace(int letterSpace);
   void setInterval(int interval);
   void setScaleLength(int scaleLength);
   int getStartX();
   int getStartY();
   int getScopeX();
   int getScopeY();
   int getCanvasX();
   int getCanvasY();
   int getLetterSpace();
   int getInterval();
   int getScaleLength();
};

#endif // CONFIG_H
