#include <Adafruit_NeoPixel.h>
#include <SD.h>

//NeoPixel setup
#define PIN       2
#define NUMPIXELS 38
Adafruit_NeoPixel strip(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

//SD card setup
const int chipSelect = 10;
File myFile;


String val;
int red;
int gre;
int blu;
int colorpos = 0;

void setup()
{
  //temporary variables for retrieving and sending last color form SD card
  bool start = false;
  bool send = true;
  String tempval;
  char tempchar;
  int tempint;
  int count = 0;

  //initialize neopixel
  strip.begin();
  strip.show();

  Serial.begin(9600);//start serial for communication
  while (!Serial);

  //initialize SD reader and wretrieve last color data
  if (!SD.begin(chipSelect))
  {
    while (true);
  }
  myFile = SD.open("datalog.txt");
  if (myFile)
  {
    while (myFile.available()) //data comes in as dec and not ascii
    {                          //this grabs data and converts dec to ascii char
      val = myFile.read();     //then parses it and saves RGB values
      tempint = val.toInt();
      tempchar = char(tempint);
      if(tempchar == 'R')
      {
        val = myFile.read();
        for(int i = 0; i < 3; i++)
        {
          val = myFile.read();
          tempint = val.toInt();
          tempchar = char(tempint);
          tempval += tempchar;
        }
        red = tempval.toInt();
        tempval = "";
      }
      if(tempchar == 'G')
      {
        val = myFile.read();
        for(int i = 0; i < 3; i++)
        {
          val = myFile.read();
          tempint = val.toInt();
          tempchar = char(tempint);
          tempval += tempchar;
        }
        gre = tempval.toInt();
        tempval = "";
      }
      if(tempchar == 'B')
      {
        val = myFile.read();
        for(int i = 0; i < 3; i++)
        {
          val = myFile.read();
          tempint = val.toInt();
          tempchar = char(tempint);
          tempval += tempchar;
        }
        blu = tempval.toInt();
        tempval = "";
      }
    }
    myFile.close();
  }

  //send retrieved data from sd and sends to main board
  while(send == true)
  {
    if(Serial.available()>0)
    {
      val = Serial.readStringUntil(':');
      if(val == "s")
      {
        if(count == 0)
        {
          val = Serial.readStringUntil('\n');
          count++;
          String tempstring = "R:" + String(red); 
          Serial.println(tempstring);
        }
        else if(count == 1)
        {
          val = Serial.readStringUntil('\n');
          count++;
          String tempstring = "G:" + String(gre); 
          Serial.println(tempstring);
        }
        else if(count == 2)
        {
          val = Serial.readStringUntil('\n');
          count++;
          String tempstring = "B:" + String(blu); 
          Serial.println(tempstring);
          send = false;
        }
      }
    }
  }
  //set retrieved color
  for(int i = 0; i < NUMPIXELS; i++)
  {
    strip.setPixelColor(i, red, gre, blu); 
  }
  strip.show();
}

void loop()
{
  //looks for color data form main board
  if(Serial.available()> 0)
  {
    val = Serial.readStringUntil(':');
    if(val == "R") //R
    {
      val = Serial.readStringUntil('\n');
      red = val.toInt();
    }
    if(val == "G")//G
    {
      val = Serial.readStringUntil('\n');
      gre = val.toInt();
    }
    if(val == "B")//B
    {
      val = Serial.readStringUntil('\n');
      blu = val.toInt();
    }
    //sets retrieved color
    for(int i = 0; i < NUMPIXELS; i++)
    {
      strip.setPixelColor(i, red, gre, blu); 
    }
    strip.show();
    //saves data in sd for next startup
    myFile = SD.open("datalog.txt", FILE_WRITE);
    if(myFile)
    {
      val = "";
      val += "R:";
      val += String(red);
      val += "G:";
      val += String(gre);
      val += "B:";
      val += String(blu);
      val += "\r";
      myFile.print(val);
      Serial.print("Val: ");
      Serial.println(val);
      myFile.close();
    }
  }
}