#include <Keypad.h>
#include <Adafruit_NeoPixel.h>
//#include "DFRobotDFPlayerMini.h"
//#include "SoftwareSerial.h"

//NeoPixel setup
#define PIN       11
#define NUMPIXELS 24
Adafruit_NeoPixel strip(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

//dfplayer setup
//all dfplayer code has been temporarily removed due to unknown bug in code
//SoftwareSerial SoftSerial(9, 10);  // RX, TX
//DFRobotDFPlayerMini myDFPlayer;

//keypad setup
const byte ROWS = 4;
const byte COLS = 3;
char hexaKeys[ROWS][COLS] = {
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};
byte rowPins[ROWS] = {5, 4, 3, 2};
byte colPins[COLS] = {6, 7, 8};
Keypad customKeypad = Keypad( makeKeymap(hexaKeys), rowPins, colPins, ROWS, COLS); 

//other values for converting keypad input to neopixel output
int redVal;
int greVal;
int bluVal;
String val = "";
int colorPos = 0;

void setup()
{
  bool wait = true;
  bool start = false;
  int bt_state = 0;
  Serial.begin(9600);//115200 with dfplayer

  /*
  //initialize dfplayer
  Serial communication with DFPlayer
  SoftSerial.begin(9600);
  Initialize Arduino serial
  myDFPlayer.setTimeOut(500);
  myDFPlayer.volume(20);
  myDFPlayer.EQ(0);
  int folder = 0;
  int song = 0;
  for(int i = 0; i < 14; i++)
  {
    folder = 1;
    song = i;
    //Serial.println(i);
    myDFPlayer.playFolder(folder, song);
    delay(2000);
  }
  */
  //initialize neopixel
  strip.begin();
  strip.show();

  //bt connection
  while(bt_state < 700)
  {
    bt_state = analogRead(A0);
  }
  //retrieve data from handset board
  Serial.println("s:");
  while(wait == true)
  {
    if(Serial.available()>0)
    {
      val = Serial.readStringUntil(':');
      if(val == "R")
      {
        val = Serial.readStringUntil('\n');
        redVal = val.toInt();
        Serial.println("s:");
      }
      else if(val == "G")
      {
        val = Serial.readStringUntil('\n');
        greVal = val.toInt();
        Serial.println("s:");
      }
      else if(val == "B")
      {
        val = Serial.readStringUntil('\n');
        bluVal = val.toInt();
        wait = false;
        val = "";
      }
    }
  }
  //set retrieved color
  for(int i = 0; i < NUMPIXELS; i++)
  {
    strip.setPixelColor(i, redVal, greVal, bluVal); 
  }
  strip.show();
}

void loop()
{
  // kepad button detection
  char customKey = customKeypad.getKey();
  //each key is assigned an audio
  if (customKey)
  {
    val += customKey;
    /*
    if(customKey == '0')
    {
      folder = 1;
      song = 0;
    }
    if(customKey == '1')
    {
      folder = 1;
      song = 1;
    }
    if(customKey == '2')
    {
      folder = 1;
      song = 2;
    }
    if(customKey == '3')
    {
      folder = 1;
      song = 3;
    }
    if(customKey == '4')
    {
      folder = 1;
      song = 4;
    }
    if(customKey == '5')
    {
      folder = 1;
      song = 5;
    }
    if(customKey == '6')
    {
      folder = 1;
      song = 6;
    }
    if(customKey == '7')
    {
      folder = 1;
      song = 7;
    }
    if(customKey == '8')
    {
      folder = 1;
      song = 8;
    }
    if(customKey == '9')
    {
      folder = 1;
      song = 9;
    }*/
    if(customKey == '*')//funtion key
    {                   //* starts the color setting process from R to G to B
      //folder = 1;
      //song = 10;
      colorPos = 1;
      val = "";
    }
    if(customKey == '#')//funtion key
    {                   //# skips setting current color R, G, or B
      if(colorPos == 1)
      {
        Serial.print("R:");
        Serial.println(redVal);
      }
      if(colorPos == 2)
      {
        Serial.print("G:");
        Serial.println(greVal);
      }
      if(colorPos == 3)
      {
        Serial.print("B:");
        Serial.println(bluVal);
      }
      //folder = 1;
      //song = 11;
      val = "";
      colorPos++;
      if(colorPos == 4)
      {
        colorPos = 0;
        for(int i = 0; i < NUMPIXELS; i++)
        {
          strip.setPixelColor(i, redVal, greVal, bluVal); 
        }
        strip.show();
      }
    }
    //myDFPlayer.playFolder(folder, song);
  }
  if(val.length() == 3 && colorPos > 0)//this reconizes each color input after pressing *
  {
    if(val.toInt() >= 256)//checks if value is useable
    {
      colorPos--;
      val = "";
    }
    else//if so then set color
    {
      colorSet(val, colorPos);
    }
    val = "";
    colorPos++;
    if(colorPos == 4)//reset and update
    {
      colorPos = 0;
      for(int i = 0; i < NUMPIXELS; i++)
      {
        strip.setPixelColor(i, redVal, greVal, bluVal); 
      }
      strip.show();
    }
  }
  
  if(val.length() == 10 && colorPos == 0)//reconizes if possible phone number for extra functions
  {
    numberCheck(val);
  }
}
String tempstring = "R:" + String(redVal); 
      Serial.println(tempstring);//send red color value to handset
String tempstring = "G:" + String(greVal); 
      Serial.println(tempstring);//send green color value to handset
String tempstring = "B:" + String(bluVal); 
      Serial.println(tempstring);//send blue color value to handset
void colorSet(String valTemp, int colorPosTemp)//function to set color on base and handset
{
  int colorVal = valTemp.toInt();
  //int folder;
  //int song;
    if(colorPosTemp == 1)
    {
      redVal = colorVal;
      String tempstring = "R:" + String(redVal); 
      Serial.println(tempstring);//send red color value to handset
    }
    if(colorPosTemp == 2)
    {
      greVal = colorVal;
      String tempstring = "G:" + String(greVal); 
      Serial.println(tempstring);//send green color value to handset
    }
    if(colorPosTemp == 3)
    {
      bluVal = colorVal;
      String tempstring = "B:" + String(bluVal); 
      Serial.println(tempstring);//send blue color value to handset
    }   
}
      
void numberCheck(String valTemp)//checks if possible phone number is valid
{
  //int folder;
  //int song;
  //array of all valid area codes
  int areaArray[488] = {201, 202, 203, 204, 205, 206, 207, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 223, 224, 225, 226, 227, 228, 229, 231, 234, 235, 236, 239, 240, 242, 246, 248, 249, 250, 251, 252, 253, 254, 256, 257, 260, 262, 263, 264, 267, 268, 269, 270, 272, 274, 276, 279, 281, 283, 284, 289, 301, 302, 303, 304, 305, 306, 307, 308, 309, 310, 311, 312, 313, 314, 315, 316, 317, 318, 319, 320, 321, 323, 324, 325, 326, 327 ,329, 330, 331, 332, 334, 336, 337, 339, 340, 341, 343, 345, 346, 347, 350, 351, 352, 353, 354, 357, 360, 361, 363, 364, 365, 367, 368, 369, 380, 382, 385, 386, 401, 402, 403, 404, 405, 406, 407, 408, 409, 410, 411, 412, 413, 414, 415, 416, 417, 418, 419, 423, 424, 425, 428, 430, 431, 432, 434, 435, 436, 437, 438, 440, 441, 442, 443, 445, 447, 448, 450, 457, 458, 463, 464, 468, 469, 470, 472, 473, 474, 475, 478, 479, 480, 483, 484, 500, 501, 502, 503, 504, 505, 506, 507, 508, 509, 510, 511, 512, 513, 514, 515, 516, 517, 518, 519, 520, 521, 522, 523, 524, 525, 526, 527, 528, 529, 530, 531, 533, 534, 539, 540, 541, 544, 548, 551, 557, 559, 561, 562, 563, 564, 566, 567, 570, 571, 572, 573, 574, 575, 577, 579, 580, 581, 582, 584, 585, 586, 587, 588, 600, 601, 602, 603, 604, 605, 606, 607, 608, 609, 610, 611, 612, 613, 614, 615, 616, 617, 618, 619, 620, 621, 622, 623, 624, 626, 628, 629, 630, 631, 633, 636, 639, 640, 641, 645, 646, 647, 649, 650, 651, 656, 657, 658, 659, 660, 661, 662, 664, 667, 669, 670, 671, 672, 678, 679, 680, 681, 682, 683, 684, 686, 689, 700, 701, 702, 703, 704 ,705, 706, 707, 708, 709, 710, 711, 712, 713, 714, 715, 716, 717, 718, 719, 720, 721, 724, 725, 726, 727, 728, 729, 730, 731, 732, 734, 737, 738, 740, 742, 743, 747, 748, 753, 754, 757, 758, 760, 762, 763, 765, 767, 769, 770, 771, 772, 773, 774, 775, 778, 779, 780, 781, 782, 784, 785, 786, 787, 800, 801, 802, 803, 804, 805, 806, 807, 808, 809, 810, 811, 812, 813, 814, 815, 816, 817, 818, 819, 820, 821, 825, 826, 828, 829, 830, 831, 832, 833, 835, 837, 838, 839, 840, 843, 844, 845, 847, 848, 849, 850, 854, 855, 856, 857, 858, 859, 860, 861, 862, 863, 864, 865, 866, 867, 868, 869, 870, 872, 873, 876, 877, 878, 879, 888, 900, 901, 902, 903, 904, 905, 906, 907, 908, 909, 910, 911, 912, 913, 914, 915, 916, 917, 918, 919, 920, 924, 925, 928, 929, 930, 931, 934, 936, 937, 938, 939, 940, 941, 942, 943, 945, 947, 948, 949, 951, 952, 954, 956, 959, 970, 971, 972, 973, 975, 978, 979, 980, 983, 984, 985, 986, 989};
  //brake up number into phone number components for checking
  String tempString = valTemp.substring(0, 2);
  int areaInt = tempString.toInt();
  tempString = valTemp.substring(3, 5);
  int nxxInt = tempString.toInt();
  tempString = valTemp.substring(6, 9);
  int xxxxInt = tempString.toInt();
  //goes through all area codes
  for(int i = 0; i < 488; i++)
  {
    if(areaInt == areaArray[i])//checks if the first 3 digits match area code
    {
      /*
      if(nxxInt == //next 3 digets)
      {
        if(xxxxInt == //last 4 digits)
        {
          //functions for light display or preset colors go here
          //send color data to handest
          String tempstring = "R:" + String(redVal); 
          Serial.println(tempstring);
          String tempstring = "G:" + String(greVal); 
          Serial.println(tempstring);
          String tempstring = "B:" + String(bluVal); 
          Serial.println(tempstring);
          //folder = 1;
          //song = 15;
          //myDFPlayer.playFolder(folder, song);
        }
      }*/
      
    }//if number isn't valid play audio and flash lights
     //may not be fully woring possibly ignore
    if(areaInt != areaArray[i] && i == 488)
    {
      for(int t = 0; t < 3; t++)
      {
        for(int i = 0; i < NUMPIXELS; i++)
        {
          strip.setPixelColor(i, 255, 0, 0);
        }
        strip.show();
        delay(500);
        for(int i = 0; i < NUMPIXELS; i++)
        {
          strip.setPixelColor(i, 0, 0, 0);
        }
        strip.show();
        delay(500);
      }
      for(int i = 0; i < NUMPIXELS; i++)
      {
        strip.setPixelColor(i, redVal, greVal, bluVal);
      }
      strip.show();
      /*
      delay(3000);
      folder = 1;
      song = 15;
      myDFPlayer.playFolder(folder, song);
      delay(4000);*/
    }
  }
}