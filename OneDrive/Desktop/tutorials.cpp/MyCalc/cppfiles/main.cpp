#include <SFML/Graphics.hpp>
#include <iostream>
using namespace sf;
using namespace std;

int main(){
    RenderWindow window(VideoMode(410,610),"CalCus");
    int buttonsPerRow = 4;
    int buttonsPerColumn = 4;
    int numberOfButtons = buttonsPerColumn*buttonsPerRow;
    int buttonWidth = 90;
    int gap = 10;

    //Draw the display surface
    RectangleShape calcDisplay(Vector2f(390,190));
    calcDisplay.setFillColor(Color::White);
    calcDisplay.setOutlineThickness(2);
    calcDisplay.setOutlineColor(Color::Black);
    calcDisplay.setPosition(gap,gap);

    std::pair<int,int> buttonPositions[numberOfButtons];
    for(int i=0; i<buttonsPerRow; i++){
        for(int j=0; j<buttonsPerColumn; j++){
            buttonPositions[i*4+j]={
                gap+j*(buttonWidth+gap),
                 gap+i*(buttonWidth+gap),
            };
        }
    }
   // RectangleShape buttoons[numberOfButtons];

    RectangleShape buttons[numberOfButtons];
    for (int i=0; i<numberOfButtons;i++){
        RectangleShape button(Vector2f(buttonWidth,buttonWidth));
        button.setPosition(buttonPositions[i].first,buttonPositions[i].second+200);
        button.setFillColor(Color(100,100,100));
        buttons[i]=button;
    }
    Font font;
    font.loadFromFile("arial.ttf");
    string buttonsLabels[]={
         "7" ,"8" ,"9" ,"/",
         "4" ,"5" ,"6" ,"*",
         "1" ,"2" ,"3" ,"-",
         "0" ,"C" ,"=" ,"+"
    };
    Text buttonsTexts[numberOfButtons];
    for(int i=0; i<numberOfButtons; i++){
        Text text(buttonsLabels[i],font,48);
        text.setFillColor(Color::White);
        int textheight=text.getGlobalBounds().height;
        int textWidth=text.getGlobalBounds().width;
        int posx = (buttons[i].getPosition().x+buttonWidth/2)-(textWidth/2);
        int posy = (buttons[i].getPosition().y+buttonWidth/2)-(textheight/2);
        text.setPosition(posx,posy);
        buttonsTexts[i]=text;
    }
   
    string input="";
    int num1=0, num2=0;
    char operation=' ';
    Text displayText(input,font,56);
    displayText.setFillColor(Color::Black);
    displayText.setPosition(10,10);


    //it was implemented by me
    RectangleShape background(Vector2f(380, 580));
    background.setFillColor(Color::Yellow);
    background.setPosition(10,10);
      displayText.setPosition(20, 20);

 //   RectangleShape background(Vector2f(380, 580));
  //  background.setFillColor(Color::Yellow);
    //background.setPosition(10, 10);

    while(window.isOpen()){
        Event event;
        while(window.pollEvent(event)){
            if(event.type == Event::Closed){
                window.close();
            }
            if(event.type == Event::MouseButtonPressed){
                for(int i=0; i<numberOfButtons; i++){
                    if(buttons[i].getGlobalBounds().contains(event.mouseButton.x, event.mouseButton.y)){
                        if(buttonsLabels[i] == "C"){
                            input = "";
                            num1 = 0;
                            num2 = 0;
                            operation = ' ';
                        }
                        else if(buttonsLabels[i] == "="){
                            try{
                               num2 = stoi(input);
                               int result = 0;
                               switch(operation){
                                 case '+': result = num1 + num2; break;
                                 case '-': result = num1 - num2; break;
                                 case '*': result = num1 * num2; break;
                                 case '/':
                                    if(num2 == 0) input = "undefined";
                                    else result = num1 / num2;
                                    break;
                                default: break;
                            }
                            if(num2 != 0 || operation != '/')
                                input = to_string(result);
                        }
                        catch(invalid_argument& e){
                            input ="Error";
                        }
                    }
                    else if(buttonsLabels[i]=="/" || buttonsLabels[i]=="*" ||
                                buttonsLabels[i]=="-" || buttonsLabels[i]=="+"){
                        try{
                            num1 = stoi(input);
                            operation = buttonsLabels[i][0];
                            input = "";
                        }
                        catch(invalid_argument& e){
                            input = "Error";
                        } 
                        
                    
    

                        
                        }
                        else{
                            input += buttonsLabels[i];
                        }
                        displayText.setString(input);
                    
                
            
                    }
                }
            }
        }

        window.clear(Color::Black);
        window.draw(background);
        window.draw(calcDisplay);
        window.draw(displayText);
        for(int i=0; i<numberOfButtons; i++){
            window.draw(buttons[i]);
            window.draw(buttonsTexts[i]);
        }
        window.display();
    }

    return 0;
}


        
        

        


 
