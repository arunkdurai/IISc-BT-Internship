 

void setup() { 

  // put your setup code here, to run once: 

pinMode(1,OUTPUT); 

pinMode(2,OUTPUT); 

  

pinMode(4,INPUT); 

pinMode(5,INPUT); 

pinMode(6,INPUT); 

pinMode(7,INPUT); 

digitalWrite(1,LOW); 

digitalWrite(2,LOW); 

Serial.begin(115200); 
 

} 

unsigned long Data[24],temp=0; 

int N=200; 

int off_N=200; 

int c=0; 

unsigned long t; 

void loop() { 

  // put your main code here, to run repeatedly: 
   
  t=millis(); // track the time 
  digitalWrite(2,LOW); 
  digitalWrite(1,HIGH); 
  delay(2); 
  
  for(int i=0;i<N;i++) 

  { 
    temp=analogRead(4);
    delayMicroseconds(50);
    Data[0]= Data[0]+temp;    
    Data[12]= Data[12]+(temp*temp);

    temp=analogRead(5);
    delayMicroseconds(50);
    Data[1]= Data[1]+temp;    
    Data[13]= Data[13]+(temp*temp);

    temp=analogRead(6);
    delayMicroseconds(50);
    Data[2]= Data[2]+temp;    
    Data[14]= Data[14]+(temp*temp);

    temp=analogRead(7);
    delayMicroseconds(50);
    Data[3]= Data[3]+temp;    
    Data[15]= Data[15]+(temp*temp);
 
    } 

  
// Data[0]=Data[0]/N; 

// Data[1]=Data[1]/N; 

// Data[2]=Data[2]/N; 

// Data[3]=Data[3]/N; 

digitalWrite(1,LOW); 
delay(10); 
digitalWrite(2,HIGH); 
delay(2); 
   for(int i=0;i<N;i++) 

   { 

    temp=analogRead(4);
    delayMicroseconds(50);
    Data[4]= Data[4]+temp;    
    Data[16]= Data[16]+(temp*temp);

    temp=analogRead(5);
    delayMicroseconds(50);
    Data[5]= Data[5]+temp;    
    Data[17]= Data[17]+(temp*temp);

    temp=analogRead(6);
    delayMicroseconds(50);
    Data[6]= Data[6]+temp;    
    Data[18]= Data[18]+(temp*temp);

    temp=analogRead(7);
    delayMicroseconds(50);
    Data[7]= Data[7]+temp;    
    Data[19]= Data[19]+(temp*temp);

    } 
  
// Data[4]=Data[4]/N; 

// Data[5]=Data[5]/N; 

// Data[6]=Data[6]/N; 

// Data[7]=Data[7]/N; 
 
digitalWrite(2,LOW); 
delay(10); 

  for(int i=0;i<off_N;i++) 

{ 

    temp=analogRead(4);
    delayMicroseconds(50);
    Data[8]= Data[8]+temp;    
    Data[20]= Data[20]+(temp*temp);

    temp=analogRead(5);
    delayMicroseconds(50);
    Data[9]= Data[9]+temp;    
    Data[21]= Data[21]+(temp*temp);

    temp=analogRead(6);
    delayMicroseconds(50);
    Data[10]= Data[10]+temp;    
    Data[22]= Data[22]+(temp*temp);

    temp=analogRead(7);
    delayMicroseconds(50);
    Data[11]= Data[11]+temp;    
    Data[23]= Data[23]+(temp*temp);

    } 

  
// Data[8]=Data[8]/N; 

// Data[9]=Data[9]/N; 

// Data[10]=Data[10]/N; 

// Data[11]=Data[11]/N; 


    Serial.print(t); 

    Serial.print(",");  

    Serial.print(Data[0]); 

    Serial.print(",");     

    Serial.print(Data[1]); 

    Serial.print(","); 

    Serial.print(Data[2]); 

    Serial.print(","); 

    Serial.print(Data[3]); 

    Serial.print(",");    

    Serial.print(Data[4]); 

    Serial.print(",");     

    Serial.print(Data[5]); 

    Serial.print(","); 

    Serial.print(Data[6]); 

    Serial.print(","); 

    Serial.print(Data[7]); 

    Serial.print(","); 

    Serial.print(Data[8]); 

    Serial.print(",");     

    Serial.print(Data[9]); 

    Serial.print(","); 

    Serial.print(Data[10]); 

    Serial.print(","); 

     Serial.print(Data[11]); 

    Serial.print(","); 

    Serial.print(Data[12]); 

    Serial.print(","); 

    Serial.print(Data[13]); 

    Serial.print(","); 

    Serial.print(Data[14]); 

    Serial.print(",");     

    Serial.print(Data[15]); 

    Serial.print(","); 

    Serial.print(Data[16]); 

    Serial.print(","); 
   
    Serial.print(Data[17]); 

    Serial.print(","); 

    Serial.print(Data[18]); 

    Serial.print(","); 

    Serial.print(Data[19]); 

    Serial.print(","); 

    Serial.print(Data[20]); 

    Serial.print(",");     

    Serial.print(Data[21]); 

    Serial.print(","); 

    Serial.print(Data[22]); 

    Serial.print(","); 
    
    Serial.println(Data[23]); 


   for (int i = 0; i < 24; i++) 
   {
    Data[i] = 0;
   }

} 