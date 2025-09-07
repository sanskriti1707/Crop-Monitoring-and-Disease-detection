// L298N Motor Pins
#define EnA 5
#define In1 4
#define In2 3


// DHT11 Sensor for temperature and humidity
#include <DFRobot_DHT11.h>
DFRobot_DHT11 DHT;
#define DHT11_PIN A0
int humid_limit = 70;




// LDR to measure light falling on it
int ldr=A0;
int light_value=0;
int light_limit = 175;


// Soil Moisture Sensor to check ammount of water in soil
int soil_moisture = A1; 
int moisture_value;  
int moisture_limit = 30;


// LCD Initialisation
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 16,2);
char * messagePadded = "        Starting Plant Monitoring System                ";

void showLetters(int printStart, int startLetter)
{
  lcd.setCursor(printStart, 1);
  for (int letter = startLetter; letter <= startLetter + 15; letter++) // Print only 16 chars in Line #2 starting 'startLetter'
  {
    lcd.print(messagePadded[letter]);
  }
  lcd.print(" ");
  delay(250);
}

//light char means रोशनी
byte light_char_1[8]={
                        B00110,
                        B00001,
                        B11111,
                        B11001,
                        B01001,
                        B10001,
                        B01001,
                        B00101
                      };

                    
byte light_char_2[8]={
                        B00000,
                        B00000,
                        B11111,
                        B11101,
                        B10101,
                        B01001,
                        B00101,
                        B00011
                      };
                      
byte light_char_3[8]={
                        B00111,
                        B00101,
                        B11111,
                        B00101,
                        B00101,
                        B11101,
                        B10101,
                        B00101
                      };



//soil moisture means मिट्टी में नमी
byte moisture_char_1[8] = {
                            B11111,
                            B10000,
                            B11111,
                            B10010,
                            B10010,
                            B10111,
                            B10110,
                            B10000
                          };

byte moisture_char_2[8] = {
                            B11111,
                            B00001,
                            B11111,
                            B00101,
                            B00101,
                            B11101,
                            B00101,
                            B00101
                          };

byte moisture_char_3[8] = {
                            B00111,
                            B00101,
                            B11111,
                            B00101,
                            B11101,
                            B10001,
                            B10001,
                            B11101
                          };

byte moisture_char_4[8] = {
                            B00000,
                            B00000,
                            B11111,
                            B00010,
                            B00010,
                            B00111,
                            B00110,
                            B00000
                          };

byte moisture_char_5[8] = {
                            B00110,
                            B00001,
                            B11111,
                            B00101,
                            B00101,
                            B11101,
                            B00101,
                            B00101
                          };

byte moisture_char_6[8] = {
                            B00000,
                            B00000,
                            B11111,
                            B00010,
                            B00010,
                            B11110,
                            B11010,
                            B00010
                          };


byte moisture_char_7[8] = {
                            B00011,
                            B00010,
                            B11111,
                            B01010,
                            B01010,
                            B11110,
                            B11010,
                            B00010
                          };


byte moisture_char_8[8] = {
                            B11000,
                            B01000,
                            B11000,
                            B01000,
                            B01000,
                            B01000,
                            B01000,
                            B01000
                          };


// temperature means तापमान
byte temp_char_1[8]= {
                        B11111,
                        B00101,
                        B00101,
                        B11101,
                        B10101,
                        B10101,
                        B10101,
                        B00000
                      };

byte temp_char_2[8]= {
                        B11111,
                        B10100,
                        B10100,
                        B11101,
                        B00101,
                        B00100,
                        B00100,
                        B00000
                      };

byte temp_char_3[8]= {
                        B11111,
                        B10101,
                        B10101,
                        B11101,
                        B10101,
                        B00101,
                        B00101,
                        B00000
                      };

byte temp_char_4[8]= {
                        B11111,
                        B00010,
                        B00010,
                        B11110,
                        B11010,
                        B11010,
                        B00010,
                        B00000
                      };




//humidity means नमी
byte hum_char_1[8]= {
                      B00000,
                      B00000,
                      B11111,
                      B00010,
                      B00010,
                      B11110,
                      B11010,
                      B00010
                    };

byte hum_char_2[8]= {
                      B00011,
                      B00010,
                      B11111,
                      B01010,
                      B01010,
                      B11110,
                      B11010,
                      B00010
                    };

byte hum_char_3[8]= {
                      B11000,
                      B01000,
                      B11111,
                      B01000,
                      B01000,
                      B01000,
                      B01000,
                      B01000
                    };

// warning means चेतावनी
byte warn_char_1[8] = {
                        B00100,
                        B00010,
                        B11111,
                        B00010,
                        B11010,
                        B01010,
                        B01110,
                        B00010
                      };

byte warn_char_2[8] = {
                        B00000,
                        B00000,
                        B11111,
                        B00101,
                        B00101,
                        B11101,
                        B10101,
                        B10101
                      };

byte warn_char_3[8] = {
                        B00000,
                        B00000,
                        B11111,
                        B00010,
                        B01110,
                        B10010,
                        B01110,
                        B00010
                      };

byte warn_char_4[8] = {
                        B00111,
                        B00101,
                        B11111,
                        B00101,
                        B00101,
                        B11101,
                        B10101,
                        B00101
                      };


// low sun light means कम सूरज की रोशनी
byte low_light_char_1 [8] = {
                              B00000,
                              B00000,
                              B11111,
                              B00100,
                              B11111,
                              B10101,
                              B11111,
                              B00100
                            };

byte low_light_char_2 [8] = {
                              B00000,
                              B00000,
                              B11111,
                              B01010,
                              B01010,
                              B11110,
                              B11010,
                              B00010
                            };

byte low_light_char_3 [8] = {
                              B00000,
                              B00000,
                              B11111,
                              B11101,
                              B10101,
                              B01111,
                              B10001,
                              B01001
                            };

byte low_light_char_4 [8] = {
                              B00000,
                              B00000,
                              B11111,
                              B01110,
                              B10010,
                              B00100,
                              B01000,
                              B00100
                            };

byte low_light_char_5 [8] = {
                              B00000,
                              B00000,
                              B11111,
                              B00001,
                              B00001,
                              B10111,
                              B10101,
                              B11101
                            };

byte low_light_char_6 [8] = {
                              B00111,
                              B00100,
                              B11111,
                              B00100,
                              B11111,
                              B10101,
                              B11111,
                              B00100
                            };

byte low_light_char_7 [8] = {
                              B10001,
                              B10000,
                              B11111,
                              B10111,
                              B10001,
                              B10010,
                              B10100,
                              B10010
                            };

byte low_light_char_8 [8] = {
                              B10000,
                              B10000,
                              B11111,
                              B10111,
                              B10001,
                              B10010,
                              B10100,
                              B10010
                            };

byte low_light_char_9 [8] = {
                              B00001,
                              B00001,
                              B11111,
                              B10001,
                              B10001,
                              B10111,
                              B10101,
                              B10001
                            };

byte low_light_char_10 [8] = {
                              B11000,
                              B01000,
                              B11111,
                              B01000,
                              B01000,
                              B01000,
                              B01000,
                              B01000
                            };


// high means उच्च
byte high_char_1 [8] = {
                        B00000,
                        B11111,
                        B01110,
                        B00010,
                        B01100,
                        B00010,
                        B10010,
                        B01110
                      };

byte high_char_2 [8] = {
                        B00000,
                        B11111,
                        B00000,
                        B00000,
                        B11101,
                        B01001,
                        B00111,
                        B00000
                      };

byte high_char_3 [8] = {
                        B00000,
                        B11111,
                        B00001,
                        B00001,
                        B11101,
                        B01001,
                        B01111,
                        B00001
                      };


// low moisture in soil means मिट्टी में कम नमी
byte str1_char_1 [8] = {
                        B11111,
                        B10001,
                        B11111,
                        B10101,
                        B10101,
                        B11111,
                        B11101,
                        B10001
                      };

byte str1_char_2 [8] = {
                        B00111,
                        B00101,
                        B11111,
                        B00101,
                        B01101,
                        B10001,
                        B10001,
                        B01101
                      };

byte str1_char_3 [8] = {
                        B01100,
                        B00010,
                        B11111,
                        B01010,
                        B01010,
                        B11110,
                        B11010,
                        B00010
                      };

byte str1_char_4 [8] = {
                        B00000,
                        B00000,
                        B11111,
                        B00100,
                        B11111,
                        B10101,
                        B11111,
                        B00100
                      };

byte str1_char_5 [8] = {
                        B00000,
                        B00000,
                        B11111,
                        B01010,
                        B01010,
                        B11110,
                        B11010,
                        B00010
                      };

byte str1_char_6 [8] = {
                        B00000,
                        B00000,
                        B11111,
                        B01010,
                        B01010,
                        B11110,
                        B11010,
                        B00010
                      };

byte str1_char_7 [8] = {
                        B00111,
                        B00101,
                        B11111,
                        B10101,
                        B10101,
                        B11101,
                        B10101,
                        B00101
                      };

// watering plants means पौधों को पानी डालना
byte str2_char_1 [8] = {
                        B00010,
                        B11111,
                        B10101,
                        B10101,
                        B11101,
                        B00101,
                        B00101,
                        B00101
                      };

byte str2_char_2 [8] = {
                        B00000,
                        B11111,
                        B11101,
                        B10001,
                        B11101,
                        B01001,
                        B01111,
                        B00001
                      };

byte str2_char_3 [8] = {
                        B10000,
                        B11100,
                        B01000,
                        B01000,
                        B01000,
                        B01000,
                        B01000,
                        B01000
                      };

byte str2_char_4 [8] = {
                        B00000,
                        B00000,
                        B11111,
                        B00100,
                        B11111,
                        B10101,
                        B11111,
                        B00100
                      };

byte str2_char_5 [8] = {
                        B10000,
                        B01000,
                        B11100,
                        B01000,
                        B01000,
                        B01000,
                        B01000,
                        B01000
                      };

byte str2_char_6 [8] = {
                        B00000,
                        B00000,
                        B11111,
                        B10101,
                        B10101,
                        B11101,
                        B00101,
                        B00101
                      };

byte str2_char_7 [8] = {
                        B00111,
                        B00101,
                        B11111,
                        B00101,
                        B00101,
                        B11101,
                        B10101,
                        B00101
                      };

byte str2_char_8 [8] = {
                        B00000,
                        B11111,
                        B00101,
                        B11101,
                        B10001,
                        B11101,
                        B00101,
                        B11101
                      };

byte str2_char_9 [8] = {
                        B00000,
                        B11111,
                        B00001,
                        B00001,
                        B11011,
                        B10101,
                        B10001,
                        B01001
                      };

byte str2_char_10 [8] = {
                          B00000,
                          B11111,
                          B00101,
                          B00101,
                          B11101,
                          B10101,
                          B00101,
                          B00101
                        };
                        
///////////////////////////////////////////////////////////////////////////////////////////  Void Setup Begins Here  ///////////////////////////////////////////////////////////////////////////////////////////

void setup()
{
  
  Serial.begin(9600);

  pinMode(buttonPin, INPUT_PULLUP);
  

  pinMode(EnA, OUTPUT);
  pinMode(In1, OUTPUT);
  pinMode(In2, OUTPUT);
  
  lcd.init();
  lcd.backlight();
  lcd.setCursor(3, 0);
  lcd.print("Hello User");
  for (int letter = 0; letter <= strlen(messagePadded) - 16; letter++) //From 0 to upto n-16 characters supply to below function
  {
    showLetters(0, letter);
  }  
}


///////////////////////////////////////////////////////////////////////////////////////////  Void Loop Begins Here  ///////////////////////////////////////////////////////////////////////////////////////////

void loop()
{  
   buttonState = digitalRead(buttonPin);
   moisture_value = analogRead(soil_moisture);
   light_value=analogRead(ldr);

   if (buttonState == HIGH)
   {
       lcd.clear();
       delay(2000);
       lcd.setCursor(0,0);// set the cursor on the first row and column
       lcd.print("Humid = ");
       lcd.print((float)DHT.humidity);//print the humidity
       lcd.print(" %");
       lcd.setCursor(0,1);//set the cursor on the second row and first column
       lcd.print("Temp = ");
       lcd.print((float)DHT.temperature);//print the temperature
       lcd.print(" C");
       
       delay(4000);
       lcd.clear();
       
       light_value=analogRead(ldr); //Reads the Value of LDR(light).
       lcd.print("Light = ");
       lcd.print(light_value);
       lcd.print(" %");
       
       lcd.setCursor(0,1);//set the cursor on the second row and first column
       
       moisture_value = analogRead(soil_moisture); 
       lcd.print("Moisture = ");
       lcd.print(887-moisture_value);
       lcd.print(" %");
       
       delay(4000);
       lcd.clear();

       if (light_value<light_limit && DHT.humidity>humid_limit)
       {
          lcd.setCursor(0,0);
          lcd.print("Warning !!!");
          lcd.setCursor(0,1);
          lcd.print("1. Low Sun Light");
          delay(300);
          lcd.setCursor(0,1);
          lcd.print("2. High Humidity");
                    
          delay(4000);
          lcd.clear();
       }
       
        
       if (light_value<light_limit)
       {
          lcd.setCursor(0,0);
          lcd.print("Warning !!!");
          lcd.setCursor(0,1);
          lcd.print("Low Sun Light");
                   
          delay(4000);
          lcd.clear();
       }
        
        
       if (DHT.humidity>humid_limit)
       {
          lcd.setCursor(0,0);
          lcd.print("Warning !!!");
          lcd.setCursor(0,1);
          lcd.print("High Humidity");
                  
          delay(4000);
          lcd.clear();
        }

        if (DHT.humidity>humid_limit || (887-moisture_value)>moisture_limit)
         {  
                analogWrite(EnA, 200);
                digitalWrite(In1, LOW);
                digitalWrite(In2, HIGH);
                delay(5000);
                digitalWrite(In1, LOW);
                digitalWrite(In2, LOW);
         }
    
         else
         {
                lcd.clear();
                delay(1000);
                lcd.setCursor(0,0);
                lcd.print("Low Soil Moisture");
                lcd.setCursor(0,1);
                lcd.print("Watering Plants");
                analogWrite(EnA, 200);
                digitalWrite(In1, HIGH);
                digitalWrite(In2, LOW);
                delay(2000);
                digitalWrite(In1, LOW);
                digitalWrite(In2, LOW);
                
         }
     }
   
     
     else
     {
          lcd.createChar(11,hum_char_1);
          lcd.createChar(1,hum_char_2);
          lcd.createChar(2,hum_char_3);
          
          lcd.createChar(3,light_char_1);
          lcd.createChar(4,light_char_2);
          lcd.createChar(5,light_char_3);
          
          lcd.createChar(6,temp_char_1);
          lcd.createChar(7,temp_char_2);
          lcd.createChar(8,temp_char_3);
          lcd.createChar(9,temp_char_4);

          lcd.createChar(51,moisture_char_1);
          lcd.createChar(52,moisture_char_2);
          lcd.createChar(53,moisture_char_3);
          lcd.createChar(54,moisture_char_4);
          lcd.createChar(55,moisture_char_5);
          lcd.createChar(56,moisture_char_6);
          lcd.createChar(57,moisture_char_7);
          lcd.createChar(58,moisture_char_8);
         
          lcd.clear();
          lcd.setCursor(0,0);
          lcd.write((uint8_t)11);
          lcd.write((uint8_t)1);
          lcd.write((uint8_t)2);
          lcd.print(" : ");
          lcd.print((float)DHT.humidity);//print the humidity
          lcd.print(" %");
  
          lcd.setCursor(0,1);
          lcd.write((uint8_t)6);
          lcd.write((uint8_t)7);
          lcd.write((uint8_t)8);
          lcd.write((uint8_t)9);
          lcd.print(" : ");
          lcd.print((float)DHT.temperature);//print the temperature
          lcd.print(" C");
  
          delay(4000);
          lcd.clear();

          light_value=analogRead(ldr); //Reads the Value of LDR(light).
          lcd.setCursor(0,0);
          lcd.write((uint8_t)3);
          lcd.write((uint8_t)4);
          lcd.write((uint8_t)5);
          lcd.print(" : ");
          lcd.print(light_value);
          lcd.print(" %");
          
          moisture_value = analogRead(soil_moisture); 
          lcd.setCursor(0,1);
          lcd.write((uint8_t)51);
          lcd.write((uint8_t)52);
          lcd.write((uint8_t)53);
          lcd.write((uint8_t)54);
          lcd.write((uint8_t)55);
          lcd.write((uint8_t)56);
          lcd.write((uint8_t)57);
          lcd.write((uint8_t)58);
          lcd.print(" : ");
          lcd.print(887-moisture_value);
          lcd.print(" %");
  
          delay(4000);
          lcd.clear();

          if (light_value<light_limit && DHT.humidity>humid_limit)
          {
             lcd.createChar(59,warn_char_1);
             lcd.createChar(60,warn_char_2);
             lcd.createChar(61,warn_char_3);
             lcd.createChar(62,warn_char_4);
    
             lcd.createChar(63,low_light_char_1);
             lcd.createChar(64,low_light_char_2);
             lcd.createChar(65,low_light_char_3);
             lcd.createChar(66,low_light_char_4);
             lcd.createChar(67,low_light_char_5);
             lcd.createChar(68,low_light_char_6);
             lcd.createChar(69,low_light_char_7);
             lcd.createChar(70,low_light_char_8);
             lcd.createChar(71,low_light_char_9);
             lcd.createChar(72,low_light_char_10);
                      
             lcd.createChar(73,high_char_1);
             lcd.createChar(74,high_char_2);
             lcd.createChar(75,high_char_3);

             lcd.createChar(11,hum_char_1);
             lcd.createChar(1,hum_char_2);
             lcd.createChar(2,hum_char_3);
             
             lcd.setCursor(0,0);
             lcd.write((uint8_t)59);
             lcd.write((uint8_t)60);
             lcd.write((uint8_t)61);
             lcd.write((uint8_t)62);
             lcd.print(" !!!");
             lcd.setCursor(0,1);
             lcd.print("1. ");
             lcd.write((uint8_t)63);
             lcd.write((uint8_t)64);
             lcd.write((uint8_t)65);
             lcd.write((uint8_t)66);
             lcd.write((uint8_t)67);
             lcd.write((uint8_t)68);
             lcd.write((uint8_t)69);
             lcd.write((uint8_t)70);
             lcd.write((uint8_t)71);
             lcd.write((uint8_t)72);
             delay(300);
             lcd.setCursor(0,1);
             lcd.print("2. ");
             lcd.write((uint8_t)73);
             lcd.write((uint8_t)74);
             lcd.write((uint8_t)75);
             lcd.print(" ");
             lcd.write((uint8_t)11);
             lcd.write((uint8_t)1);
             lcd.write((uint8_t)2);
                      
             delay(4000);
             lcd.clear();
          }
          
          
          if (light_value<light_limit)
          {
             lcd.createChar(59,warn_char_1);
             lcd.createChar(60,warn_char_2);
             lcd.createChar(61,warn_char_3);
             lcd.createChar(62,warn_char_4);

             lcd.createChar(63,low_light_char_1);
             lcd.createChar(64,low_light_char_2);
             lcd.createChar(65,low_light_char_3);
             lcd.createChar(66,low_light_char_4);
             lcd.createChar(67,low_light_char_5);
             lcd.createChar(68,low_light_char_6);
             lcd.createChar(69,low_light_char_7);
             lcd.createChar(70,low_light_char_8);
             lcd.createChar(71,low_light_char_9);
             lcd.createChar(72,low_light_char_10);       
             
             lcd.setCursor(0,0);
             lcd.write((uint8_t)59);
             lcd.write((uint8_t)60);
             lcd.write((uint8_t)61);
             lcd.write((uint8_t)62);
             lcd.print(" !!!");
             lcd.setCursor(0,1);
             lcd.write((uint8_t)63);
             lcd.write((uint8_t)64);
             lcd.write((uint8_t)65);
             lcd.write((uint8_t)66);
             lcd.write((uint8_t)67);
             lcd.write((uint8_t)68);
             lcd.write((uint8_t)69);
             lcd.write((uint8_t)70);
             lcd.write((uint8_t)71);
             lcd.write((uint8_t)72);
                     
             delay(4000);
             lcd.clear();
          }
          
          
          if (DHT.humidity>humid_limit)
          {
             lcd.createChar(59,warn_char_1);
             lcd.createChar(60,warn_char_2);
             lcd.createChar(61,warn_char_3);
             lcd.createChar(62,warn_char_4);

             lcd.createChar(73,high_char_1);
             lcd.createChar(74,high_char_2);
             lcd.createChar(75,high_char_3);

             lcd.createChar(11,hum_char_1);
             lcd.createChar(1,hum_char_2);
             lcd.createChar(2,hum_char_3);
             
             lcd.setCursor(0,0);
             lcd.write((uint8_t)59);
             lcd.write((uint8_t)60);
             lcd.write((uint8_t)61);
             lcd.write((uint8_t)62);
             lcd.print(" !!!");
             lcd.setCursor(0,1);
             lcd.write((uint8_t)73);
             lcd.write((uint8_t)74);
             lcd.write((uint8_t)75);
             lcd.print(" ");
             lcd.write((uint8_t)11);
             lcd.write((uint8_t)1);
             lcd.write((uint8_t)2);
                     
             delay(4000);
             lcd.clear();
          }

          if (DHT.humidity>humid_limit || (887-moisture_value)>moisture_limit)
           {  
                  analogWrite(EnA, 200);
                  digitalWrite(In1, LOW);
                  digitalWrite(In2, HIGH);
                  delay(5000);
                  digitalWrite(In1, LOW);
                  digitalWrite(In2, LOW);
           }
           
           else
            {
                  lcd.createChar(81,str1_char_1);
                  lcd.createChar(82,str1_char_2);
                  lcd.createChar(83,str1_char_3);
                  lcd.createChar(84,str1_char_4);
                  lcd.createChar(85,str1_char_5);
                  lcd.createChar(86,str1_char_6);
                  lcd.createChar(87,str1_char_7);
        
                  lcd.createChar(91,str2_char_1);
                  lcd.createChar(92,str2_char_2);
                  lcd.createChar(93,str2_char_3);
                  lcd.createChar(94,str2_char_4);
                  lcd.createChar(95,str2_char_5);
                  lcd.createChar(96,str2_char_6);
                  lcd.createChar(97,str2_char_7);
                  lcd.createChar(98,str2_char_8);
                  lcd.createChar(99,str2_char_9);
                  lcd.createChar(100,str2_char_10);
                  
                  delay(1000);
                  lcd.setCursor(0,0);
                  lcd.write((uint8_t)81);
                  lcd.write((uint8_t)82);
                  lcd.write((uint8_t)83);
                  lcd.write((uint8_t)84);
                  lcd.write((uint8_t)85);
                  lcd.write((uint8_t)86);
                  lcd.write((uint8_t)87);
                  lcd.setCursor(0,1);
                  lcd.write((uint8_t)91);
                  lcd.write((uint8_t)92);
                  lcd.write((uint8_t)93);
                  lcd.write((uint8_t)94);
                  lcd.write((uint8_t)95);
                  lcd.write((uint8_t)96);
                  lcd.write((uint8_t)97);
                  lcd.write((uint8_t)98);
                  lcd.write((uint8_t)99);
                  lcd.write((uint8_t)100);
                  analogWrite(EnA, 200);
                  digitalWrite(In1, HIGH);
                  digitalWrite(In2, LOW);
                  delay(2000);
                  digitalWrite(In1, LOW);
                  digitalWrite(In2, LOW);
                  
           }
 
     }

}