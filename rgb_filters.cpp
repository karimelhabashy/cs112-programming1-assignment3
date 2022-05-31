/*
FCI - Programming 1 - 2022 - Assignment 3
Program Name: Photo Editing Application
Last Modification Date: 23/04/2022
Author1 and ID and Group: Ahmed Younes, 20210519, B
Author2 and ID and Group: Karim Ahed Tawfik El-Habashy, 20210503, B
Author3 and ID and Group: Mohamed Salih Mohamed Nour. 20210870. B
Purpose: Perform some filters on RGB scale photos
Phase 2: 12 Filters are ready.
 */
#include <bits/stdc++.h>
#include "bmplib.cpp"

using namespace std;
unsigned char image[SIZE][SIZE][RGB];
unsigned char image2[SIZE][SIZE][RGB];
unsigned char newImage[SIZE][SIZE][RGB];

//--------------------------------------------------------
//function responsible for validating the choices input by the user
bool isvalid(string& str, int no_of_choices)
{
    bool con = false;
    int range_checker;
    if (no_of_choices == 14)
    {
        regex isvalid("[0-9]+");
        if ((regex_match(str, isvalid))) {
            range_checker = stoi(str);
            if (range_checker <= 14 and range_checker > 0)
                con = true;
        }
    }
    else if(no_of_choices == 2)
    {
        regex isvalid("[1-2]");
        con =  regex_match(str, isvalid);
    }
    else if(no_of_choices == 3)
    {
        regex isvalid("[1-3]");
        con = regex_match(str, isvalid);
    }
    else if(no_of_choices == 4)
    {
        regex isvalid("[1-4]");
        con = regex_match(str, isvalid);
    }
    else if (no_of_choices == 0)
    {
        regex isvalid("[0-9]+");
        con = regex_match(str, isvalid);
    }

    return con;
}

//--------------------------------------------------------
//function responsible for loading the image
void loadImage()
{
    char ImageFileName[100];
    cout << "Please enter the source image file name: \n>>";
    cin.getline(ImageFileName, 100);
    strcat(ImageFileName, ".bmp");
    readRGBBMP(ImageFileName, image);
}

//--------------------------------------------------------
//function responsible for loading image 2 used in merging
void loadImage2(){
    char imageFileName[100];
    cout << "Please enter the source image file:\n>>" ;
    cin.getline(imageFileName, 100);
    strcat (imageFileName, ".bmp");
    readRGBBMP ( imageFileName, image2);
}

//--------------------------------------------------------
//function responsible for saving the image
void saveImage()
{
    char ImageFileName[100];
    cout << "Please enter the target image file name: \n>>";
    cin.getline(ImageFileName, 100);
    strcat(ImageFileName, ".bmp");
    writeRGBBMP(ImageFileName, image);
}

//--------------------------------------------------------
// function to dark our photo and checking that no over flow will occur
void darkenImage(){
    for (int i = 0; i < SIZE; i++){
        for (int j = 0; j < SIZE; j++){
            for (int x = 0; x < RGB; x++)

                if (image [i][j][x] <= 50){
                    image [i][j][x] = 0;

                }
                else image [i][j][x] -= 50 ;

        }
    }
}

//--------------------------------------------------------
// function to light up our photo and checking that no overflow will occur
void lightenImage(){
    for (int i =0; i < SIZE; i++){
        for (int j = 0; j < SIZE; j++){
            for(int x = 0; x < RGB; x++)


                if (image [i][j][x] >=206){
                    image [i][j][x] = 200;
                }
                else image [i][j][x] +=50;

        }
    }
}

//--------------------------------------------------------
//function responsible for shirnking images
//factor here is the number that you want your pixels to be divided by
//for example if factor = 2, image = 128*128
void shrinkImage(){
    int factor;
    string fac;
    while (true){

        cout << "Please enter the factor you would like to shrink the image: \n>>";
        getline(cin, fac);
        if (isvalid(fac, 0)){
            factor = stoi(fac);
            break;
        }
        else{
            cout << "Invalid Input\n";
        }
    }
    for (int i =0; i < SIZE / factor ; i++){
        for (int j = 0; j < SIZE / factor; j++){
            for ( int x = 0; x < RGB ; x++)
                image2[i][j][x] = image[i * factor][j * factor][x];
        }
    }
    for (int i =0; i < SIZE / factor ; i++){
        for (int j = 0; j < SIZE / factor; j++){
            for ( int x = 0; x < RGB ; x++)
                image[i][j][x] = image[i][j][x];
        }
    }
}

//--------------------------------------------------------
//Iterative loops change the nature of each pixel to black and white.
void black_white() {

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j< SIZE; j++) {
            for (int k = 0; k < RGB ; k++) {
                if (image[i][j][k] > 255)
                {
                    image[i][j][k]= image[i][j][0] - image[i][j][k];
                }
                else
                {
                    image[i][j][k] = image[i][j][1];
                }
            }
        }
    }

}

//--------------------------------------------------------
//function responsible for inverting the image giving its negative
void invertImage(){
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            for (int k = 0; k < 3; k++)
            {
                image[j][i][k] = 255 - image[j][i][k];
            }

        }
    }
}

//--------------------------------------------------------
//function responsible for blurring image
void blurImage(){
    int x,y,z;
    for (int i =0 ; i < SIZE -1  ; i++){
        for (int j = 0; j < SIZE -1; j++){
            for (int y = 0; y < RGB; y++){

                x = (int) image[i][j][y]+ (int) image[i][j+1][y]+(int) image[i][j-1][y]+
                        (int) image[i-1][j][y]+(int) image[i-1][j+1][y]+(int) image[i-1][j-1][y]+(int) image[i+1][j][y]+
                        (int) image[i+1][j-1][y]+(int) image[i+1][j+1][y];

                z = x /9;

                if (z > 255){
                    z = 255;
                }
                image2[i][j][y] = z;
            }
        }
    }
    for (int i =0 ; i < SIZE -1  ; i++) {
        for (int j = 0; j < SIZE - 1; j++) {
            for (int y = 0; y < RGB; y++) {
                image[i][j][y] = image2[i][j][y];
            }
        }
    }

}

//-------------------------------------------------------
//function for merging two images
void mergeImages()
{
    for (int i =0; i < SIZE; i++){
        for (int j = 0; j < SIZE; j++){
            for(int X = 0; X < RGB; X++)
                newImage[i][j][X] = (image [i][j][X] + image2[i][j][X]) / 2 ;
    }
    }
    for (int i =0; i < SIZE; i++){
        for (int j = 0; j < SIZE; j++) {
            for (int X = 0; X < RGB; X++)
                image[i][j][X] = newImage[i][j][X];
        }
    }

}

//-------------------------------------------------------
//function responsible for rotating the images
void rotateImage(){
    int no_of_choices = 3, choice;
    string choices;
    unsigned char r_image[SIZE][SIZE][RGB];
    while (true)
    {
        cout << "Do you want to rotate the image by:\n";
        cout << "1- 90 Degrees\n2- 180 Degrees\n3- 270 Degrees\n";
        cout << "Please enter your choice, either 1 or 2 or 3\n>>";
        getline(cin, choices);
        if (isvalid(choices, no_of_choices))
        {
            choice = stoi(choices);
            break;
        }
        else
            cout << "Invalid Input\n";
    }
    while (choice != 0)
    {
        for (int i = 0; i < SIZE; i++)
        {
            for (int j = 0; j < SIZE; j++)
            {
                for (int k = 0; k < 3; k++)
                {
                    r_image[j][255 - i][k] = image[i][j][k];
                }
            }

        }

        for (int i = 0; i < SIZE; i++)
        {
            for (int j = 0; j < SIZE; j++)
            {
                for (int k = 0; k < 3; k++)
                {
                    image[i][j][k] = r_image[i][j][k];
                }
            }
        }
        choice--;
    }
}

//---------------------------------------------------------
// function responsible for detecting the edges of an image
void detectEdge(){

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            for (int k = 0; k < RGB; k++)
            {
                if (image[i][j][k] > 255)
                    image[i][j][k] = image[i][j][0];
                else
                    image[i][j][k] = image[i][j][1];
            }

        }

    }

    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            for (int k = 0; k < RGB; ++k)
            {
                int x = (image[i - 1][j][k] + image[i + 1][j][k] - 2 * image[i][j][k]);
                int y = (image[i][j - 1][k] + image[i][j + 1][k] - 2 * image[i][j][k]);
                if ( (i - 1 > 0 and i + 1 < 255 and j - 1 > 0) or (j + 1 < 255) )
                    newImage[i][j][k] = 255 * 3 - x - y;
                else
                    newImage[i][j][k] = 255;
            }
        }
    }
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            for (int k = 0; k < RGB; ++k)
            {
                image[i][j][k] = newImage[i][j][k];
            }
        }
    }
}

//--------------------------------------------------------
//function responsible for flipping the image
void flipImage() {
    for (int i = 0; i < SIZE/2 ; i++) {
        for (int j = 0; j< SIZE; j++) {
            for (int k = 0; k < RGB ; k++) {
                //swap the original image by flip the image

                swap(image[i][j][k], image[255-i][255-j][k]);

            }
        }
    }
}

//---------------------------------------------------------
// Function responsible to enlarge a chosen quarter of the image
void enlargeImage(){
    int no_of_choices = 4, choice;
    string choices;
    unsigned char chosenQuarter[SIZE][SIZE][RGB];

    while (true)
    {
        cout << "Which quarter of the image would you like to enlarge:\n";
        cout << "1- First Quarter\n2- Second Quarter\n3- Third Quarter\n4- Fourth Quarter\n";
        cout << "Please enter your choice, either 1 or 2 or 3 or 4\n>>";
        getline(cin, choices);
        if (isvalid(choices, no_of_choices))
        {
            choice = stoi(choices);
            break;
        }
        else
            cout << "Invalid Input\n";
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            for (int k =0; k < 3; k++){

                switch (choice) {
                    case 1:
                    {
                        chosenQuarter[i][j][k] = image[i / 2][j / 2 - SIZE][k]; //first quartile
                        break;
                    }
                    case 2:
                    {
                        chosenQuarter[i][j][k] = image[(i / 2)][(j / 2) - SIZE / 2][k]; //second quartile
                        break;
                    }
                    case 3:
                    {
                        chosenQuarter[SIZE - i][j - SIZE][k] = image[SIZE - i / 2][j / 2][k]; //third quartile
                        break;
                    }
                    case 4:
                    {
                        chosenQuarter[255 - i][255 - j][k] = image[SIZE - i / 2][SIZE - j / 2][k]; // forth quartile
                        break;
                    }
                }

            }
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            for (int k = 0; k < 3; k++) {
                image[i][j][k] = chosenQuarter[i][j][k];
            }
        }
    }

}

//--------------------------------------------------------
// Function responsible to shuffle the image in an entered order
void shuffleImage(){
    unsigned char firstQuarter[SIZE / 2][SIZE / 2][RGB], secondQuarter[SIZE / 2][SIZE / 2][RGB], thirdQuarter[SIZE / 2][SIZE / 2][RGB];
    unsigned char fourthQuarter[SIZE / 2][SIZE / 2][RGB];
    bool val = true;
    int nchoices = 4, order1, order2, order3, order4;
    string o1, o2, o3, o4;
    for (int i = 0; i < SIZE / 2; i++) {
        for (int j = 0; j < SIZE / 2; j++) {
            for (int k = 0; k < 3; k++) {
                firstQuarter[i][j][k] = image[i][j][k];
                secondQuarter[i][j][k] = image[i][j + 128][k];
                thirdQuarter[i][j][k] = image[i + 128][j][k];
                fourthQuarter[i][j][k] = image[128 + i][128 + j][k];
            }
        }
    }
    cout << "Now the image is divided into 4 sections:\n"
            "1 - The first section is the top left quarter\n"
            "2 - The second section is the top right corner\n"
            "3 - The third section is the bottom left corner\n"
            "4 - The fourth section is the bottom right corner\n";

    while (true) {
        cout << "Please enter the order you would like to shuffle the image.\nFirst order >>";
        getline(cin, o1);
        cout << "Second order >>"; getline(cin, o2);
        cout << "Third order >>"; getline(cin, o3);
        cout << "Fourth order >>"; getline(cin, o4);
        if (isvalid(o1, nchoices) and isvalid(o2, nchoices) and isvalid(o3, nchoices) and isvalid(o4, nchoices)) {
            order1 = stoi(o1);
            order2 = stoi(o2);
            order3 = stoi(o3);
            order4 = stoi(o4);
            int orders[4] = {order1, order2, order3, order4};
            for (int i = 0; i < 3; i++) {
                for (int j = i + 1; j < 4; j++) {
                    if (orders[i] == orders[j]) {
                        cout << "You cannot choose the same quarter twice.\n"
                                "Please make sure to choose each quarter only once\n";
                        val = false;
                        break;
                    }
                }
                if (!val) {
                    break;
                }
            }
            if (val)
                break;
        } else {
            cout << "Invalid Input\n";
        }
    }
    for (int i = 0; i < SIZE / 2; i++) {
        for (int j = 0; j < SIZE / 2; j++) {
            for (int k = 0; k < 3; k++) {

                switch (order1) {
                    case 1: {
                        image[i][j][k] = firstQuarter[i][j][k];
                        break;
                    }
                    case 2: {
                        image[i][j][k] = secondQuarter[i][j][k];
                        break;
                    }
                    case 3: {
                        image[i][j][k] = thirdQuarter[i][j][k];
                        break;
                    }
                    case 4: {
                        image[i][j][k] = fourthQuarter[i][j][k];
                        break;
                    }
                }

                switch (order2) {
                    case 1: {
                        image[i][j + 128][k] = firstQuarter[i][j][k];
                        break;
                    }
                    case 2: {
                        image[i][j + 128][k] = secondQuarter[i][j][k];
                        break;
                    }
                    case 3: {
                        image[i][j + 128][k] = thirdQuarter[i][j][k];
                        break;
                    }
                    case 4: {
                        image[i][j + 128][k] = fourthQuarter[i][j][k];
                        break;
                    }

                }
                switch (order3) {
                    case 1: {
                        image[i + 128][j][k] = firstQuarter[i][j][k];
                        break;
                    }
                    case 2: {
                        image[i + 128][j][k] = secondQuarter[i][j][k];
                        break;
                    }
                    case 3: {
                        image[i + 128][j][k] = thirdQuarter[i][j][k];
                        break;
                    }
                    case 4: {
                        image[i + 128][j][k] = fourthQuarter[i][j][k];
                        break;
                    }

                }

                switch (order4) {
                    case 1: {
                        image[i + 128][j + 128][k] = firstQuarter[i][j][k];
                        break;
                    }
                    case 2: {
                        image[i + 128][j + 128][k] = secondQuarter[i][j][k];
                        break;
                    }
                    case 3: {
                        image[i + 128][j + 128][k] = thirdQuarter[i][j][k];
                        break;
                    }
                    case 4: {
                        image[i + 128][j + 128][k] = fourthQuarter[i][j][k];
                        break;
                    }
                }

            }
        }
    }
}

//---------------------------------------------------------
//function responsible to mirror a specific part of the image
void mirrorImage() {
    //input the number of part filter
    string ans;
    int answer;
    //option of filter
    while (true){
        cout << "What part do you want to mirror?"<<endl;
        cout << "1- Vertical half \n2- Horizontal half\n3-Half vertical half\n4- Half horizontal half\nPlease enter your choice >>";
        getline(cin, ans);
        if (isvalid(ans,4)){
            answer = stoi(ans);
            break;
        }
        else{
        cout << "Invalid Input\n";
        }
    }

    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j< SIZE; j++) {
            for (int k = 0; k < RGB; k++) {
                switch (answer){
                case 1:
                {
                    image[255 - i][j][k] = image[i][j][k];
                    break;
                }
                case 2:
                {
                    image[i][255 - j][k] = image[i][j][k];
                    break;
                }
                case 3:
                {
                    image[i][j][k] = image[i][SIZE - j][k];
                    break;
                }
                case 4:
                {
                    image[i][j][k] = image[SIZE - i][j][k];
                    break;
                }
            }
        }
    }
    }
}


//--------------------------------------------------------
int main() {
    bool con = false;
    string fchoice;
    int nchoices = 14, filter, cn;
    bool cont = true;
    cout << "Ahlan ya user ya 7abibi <3" << endl;
    loadImage();
    while (cont) {
        while (!con) {
            cout << "What filter do you like to apply on this photo?\n";
            cout << " 1- Black & White Filter\n"
                    " 2- Invert Filter\n"
                    " 3- Merge Filter\n"
                    " 4- Flip Image\n"
                    " 5- Darken and Lighten Image\n"
                    " 6- Rotate Image\n"
                    " 7- Detect Image Edges\n"
                    " 8- Enlarge Image\n"
                    " 9- Shrink Image\n"
                    "10- Mirror 1/2 Image\n"
                    "11- Shuffle Image\n"
                    "12- Blur Image\n\n\n"
                    "13- Exit\n"
                    "14- Save Image\n\n\n";

            cout << "Please enter the number of your choice\n>>";
            getline(cin, fchoice);
            if (isvalid(fchoice, nchoices)) {
                filter = stoi(fchoice);
                con = true;
            }
            else{
                cout << "Invalid Input\n\n";
            }
        }
        switch (filter) {
            case 1:{
                black_white();
                break;
            }
            case 2: {
                invertImage();
                break;
            }
            case 3: {
                loadImage2();
                mergeImages();
                break;
            }
            case 4: {
                flipImage();
                break;
            }
            case 5: {
                while (true) {
                    cout << "Please choose from the following list:\n";
                    cout << "1- Darken the photo\n"
                            "2- lighten the photo\n";
                    cout << "Please enter the number of your choice\n>>";
                    getline(cin, fchoice);
                    if (isvalid(fchoice, 2)) {
                        filter = stoi(fchoice);
                        break;
                    }
                }
                switch (filter) {
                    case 1:
                        darkenImage();
                        break;
                    case 2:
                        lightenImage();
                        break;
                    default:
                        cout << "Invalid input\n";
                }
                break;
            }
            case 6:{
                rotateImage();
                break;
            }
            case 7: {
                detectEdge();
                break;
            }
            case 8: {
                enlargeImage();
                break;
            }
            case 9: {
                shrinkImage;
                break;
            }
            case 10: {
                mirrorImage();
                break;
            }
            case 11: {
                shuffleImage();
                break;
            }
            case 12: {
                blurImage();
                break;
            }
            case 13: {
                cout << "\nHave a nice day my friend ;) <3\n\n";
                exit(0);
            }
            case 14 :
                saveImage();
                break;
        }
        cout << "\nHope you are enjoying our program >_< <3\n\n";
        while (true)
        {
            cout << "Please choose from the following list:\n"
                    "1- Perform another filter on the same photo\n"
                    "2- Perform filters on another photo\n"
                    "3- Save Image and Exit\n\n>>";
            getline(cin, fchoice);
            if (isvalid(fchoice, 3)) {
                cn = stoi(fchoice);
                break;
            }
            else{
                cout << "Invalid Input\n\n";
            }
        }
        switch (cn)
        {
            case 1:{
                cout << "Seems like you are enjoying editing this photo\n\n";
                con = false;
                break;
            }
            case 2:{
                cout << "\nBefore proceeding, let's save the previous photo\n\n";
                saveImage();
                cout << "\nNow we are ready for the new journey!! HURRAY!!!\n\n";
                loadImage();
                con = false;
                break;
            }
            case 3:{
                saveImage();
                cout << "We are glad you chose us\nHope you liked our program\n\n";
                cont = false;
                break;
            }
        }

    }
    return 0;
}