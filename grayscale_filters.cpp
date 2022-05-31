/*
FCI - Programming 1 - 2022 - Assignment 3
Program Name: Photo Editing Application
Last Modification Date: 23/04/2022
Author1 and ID and Group: Ahmed Younes, 20210519, B
Author2 and ID and Group: Karim Ahed Tawfik El-Habashy, 20210503, B
Author3 and ID and Group: Mohamed Nour, 20210870, B

Purpose: Perform some filters on gray scale photos

Phase 2: All 12 filters are ready.
 */
#include <bits/stdc++.h>
#include "bmplib.cpp"

using namespace std;
unsigned char image[SIZE][SIZE];
unsigned char image2[SIZE][SIZE];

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
    readGSBMP(ImageFileName, image);
}

//--------------------------------------------------------
//function responsible for loading image 2 used in merging
void loadImage2(){
    char imageFileName[100];
    cout << "Please enter the second source image file name: \n>>";
    cin.getline(imageFileName, 100);
    strcat (imageFileName, ".bmp");
    readGSBMP ( imageFileName, image2);
}

//--------------------------------------------------------
//function responsible for saving the image
void saveImage()
{
    char ImageFileName[100];
    cout << "Please enter the target image file name: \n>>";
    cin.getline(ImageFileName, 100);
    strcat(ImageFileName, ".bmp");
    writeGSBMP(ImageFileName, image);
}

//--------------------------------------------------------
//function responsible for turning the image to black and white
void Black_white() {
    int deg, nchoices =0;
    string degree;
    while (true){
        cout <<"please enter the degree of black and white: "<<endl;
        cout <<"It is recommended to use 90° to 180° degrees ."<<endl;

        getline(cin, degree);
        if (isvalid(degree, nchoices))
        {
            deg = stoi(degree);
            break;
        }
        else{
            cout << "Invalid input\n";
        }
    }
    //Iterative loops change the nature of each pixel to black and white.
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j< SIZE; j++) {

            if (image[i][j] > deg)
                image[i][j] = deg*2;
            else
                image[i][j] = 0;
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
            image[j][i] = 255 - image[j][i];
        }
    }
}

//_________________________________________
//function responsible for flipping the image
void flipImage() {
    for (int i = 0; i < SIZE/2 ; i++) {
        for (int j = 0; j< SIZE; j++) {
            swap(image[i][j], image[255-i][255-j]);
        }
    }
}

//--------------------------------------------------------
//function responsible for merging twos photos
void MergeTwoImage() {
    unsigned char image3[SIZE][SIZE];
    loadImage2();
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            image3[i][j] = (image[i][j] + image2[i][j]) / 2;
        }
    }
    for (int i = 0; i < SIZE; i++)
    {
        for (int j = 0; j < SIZE; j++)
        {
            image[i][j] = image3[i][j];
        }
    }
}

//--------------------------------------------------------
//function responsible for lightening the photo
void lightImage(){
    for (int i = 0; i < SIZE; i++){
        for (int j = 0; j < SIZE; j++){


            if (image [i][j] >=206){
                image [i][j] = 200;
            }
            else image [i][j] +=50;
        }
    }
}

//--------------------------------------------------------
//function responsible for darkening the photo
void darkImage(){
    for (int i =0; i < SIZE; i++){
        for (int j = 0; j < SIZE; j++){


            if (image [i][j] <= 50){
                image [i][j] = 0;

            }
            else image [i][j] -= 50 ;

        }
    }
}

//--------------------------------------------------------
//function responsible for rotating the images
void rotateImage()
{
    int no_of_choices = 3, choice;
    string choices;
    unsigned char r_image[SIZE][SIZE];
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
                r_image[j][255 - i] = image[i][j];
            }
        }

        for (int i = 0; i < SIZE; i++)
        {
            for (int j = 0; j < SIZE; j++)
            {
                image[i][j] = r_image[i][j];
            }
        }
        choice--;
    }
}

//--------------------------------------------------------
//This function determines the edges in the image and prints it as if it were drawn.
void Detect_edge()
{

    for (int i = 0; i < 255; i++) {
        for (int j =0; j < 256; j++) {
            if (abs(image[i][j]- image[i][j+1] > 24)){
                image[i][j] = 0;
            }
            else {

                image[i][j] = 255;
            }
        }
    }
}

//--------------------------------------------------------
// Function responsible to enlarge a chosen quarter of the image
void enlargeImage(){
    int no_of_choices = 4, choice;
    string choices;
    unsigned char chosenQuarter[SIZE][SIZE];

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
        for (int j = 0; j< SIZE; j++) {

            switch (choice) {
                case 1:
                {
                    chosenQuarter[i][j] = image[(i / 2)][(j / 2) - SIZE / 2]; //first quartile
                    break;
                }
                case 2:
                {
                    chosenQuarter[i][j] = image[i / 2][j / 2 - SIZE]; //second quartile
                    break;
                }
                case 3:
                {
                    chosenQuarter[255 - i][255 - j] = image[SIZE - i / 2][SIZE - j / 2]; //third quartile
                    break;
                }
                case 4:
                {
                    chosenQuarter[SIZE - i][j - SIZE] = image[SIZE - i / 2][j / 2];// forth quartile
                    break;
                }
            }

        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {

            image[i][j] = chosenQuarter[i][j];
        }
    }

}

//--------------------------------------------------------
// Function responsible to shrink the image by a specific factor
// The factor here is the number that you want your pixels to be divided by
// - For example if factor = 2, image = 128*128
void shrinkImage(){
    int factor ;
    string fac;
    while (true){
        cout << "Please enter the factor that will be used in shrinking the photo\n>>";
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

            image2[i][j] = image[i * factor][j * factor];
        }
    }

    for (int i = 0; i < SIZE; i++){
        for (int j = 0; j < SIZE ; j++){

            image[i][j] = image2[i][j];
        }
    }
}

//--------------------------------------------------------
// Function responsible for mirroring a specific half of the image
void mirrorImage() {
    //input the number of part filter
    string ans;
    int answer;
    while (true) {

        //option of filter
        cout << "Which part do you want to mirror?\n";
        cout << "1- Vertical half \n2- Horizontal half\n3- Half vertical half \n4- Half horizontal half\n";
        getline(cin, ans);
        if (isvalid(ans, 4)){
            answer = stoi(ans);
            break;
        }
        else{
            cout << "Invalid Input\n";
        }
    }
    // 2 loops to process pixel in image
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j< SIZE; j++) {
            switch (answer) {
                case 1:
                    image[255 - i][j] = image[i][j];
                case 2:
                    image[i][255 - j] = image[i][j];
                case 3:
                    image[i][j] = image[i][SIZE - j];
                case 4:
                    image[i][j] = image[SIZE - i][j];
            }
        }
    }
}

//--------------------------------------------------------
// Function responsible to shuffle the image in an entered order
void shuffleImage(){
    unsigned char firstQuarter[SIZE/2][SIZE/2], secondQuarter[SIZE/2][SIZE/2], thirdQuarter[SIZE/2][SIZE/2];
    unsigned char fourthQuarter[SIZE/2][SIZE/2];
    bool val = true;
    int nchoices = 4, order1, order2, order3, order4;
    string o1, o2, o3, o4;
    for (int i = 0; i < SIZE/2; i++){
        for (int j = 0; j < SIZE/2; j++){
            firstQuarter[i][j]  = image[i][j];
            secondQuarter[i][j] = image[i][j + 128];
            thirdQuarter[i][j]  = image[i + 128][j];
            fourthQuarter[i][j] = image[128 + i][128 + j];
        }
    }
    cout << "Now the image is divided into 4 sections:\n"
            "1 - The first section is the top left quarter\n"
            "2 - The second section is the top right corner\n"
            "3 - The third section is the bottom left corner\n"
            "4 - The fourth section is the bottom right corner\n";
    while (true){
        cout << "Please enter the order in which you would like the image to be shuffled with.\nFirst order >>";
        getline(cin, o1);
        cout << "Second order >>"; getline(cin, o2);
        cout << "Third order >>" ; getline(cin, o3);
        cout << "Fourth order >>"; getline(cin, o4);
        if(isvalid(o1, nchoices) and isvalid(o2, nchoices) and isvalid(o3, nchoices) and isvalid(o4, nchoices)){
            order1 = stoi(o1);
            order2 = stoi(o2);
            order3 = stoi(o3);
            order4 = stoi(o4);
            int orders[4] = {order1, order2, order3, order4};
            for (int i = 0; i < 3; i++)
            {
                for (int j = i + 1; j < 4; j++)
                {
                    if (orders[i] == orders[j])
                    {
                        cout << "You cannot choose the same quarter twice.\n"
                                "Please make sure to choose each quarter only once\n";
                        val = false;
                        break;
                    }
                }
                if (!val){
                    break;
                }
            }
            if (val)
                break;
        }
        else{
            cout << "Invalid Input\n";
        }
    }
    for (int i = 0; i < SIZE/2; i++){
        for (int j = 0; j < SIZE/2; j++){

            switch (order1){
                case 1:{
                    image[i][j]  = firstQuarter[i][j];
                    break;
                }
                case 2:{
                    image[i][j]  = secondQuarter[i][j];
                    break;
                }
                case 3:{
                    image[i][j]  = thirdQuarter[i][j];
                    break;
                }
                case 4:{
                    image[i][j]  = fourthQuarter[i][j];
                    break;
                }
            }

            switch (order2){
                case 1:{
                    image[i][j + 128]  = firstQuarter[i][j];
                    break;
                }
                case 2:{
                    image[i][j + 128]  = secondQuarter[i][j];
                    break;
                }
                case 3:{
                    image[i][j + 128]  = thirdQuarter[i][j];
                    break;
                }
                case 4:{
                    image[i][j + 128]  = fourthQuarter[i][j];
                    break;
                }

            }
            switch (order3){
                case 1:{
                    image[i + 128][j]  = firstQuarter[i][j];
                    break;
                }
                case 2:{
                    image[i + 128][j]  = secondQuarter[i][j];
                    break;
                }
                case 3:{
                    image[i + 128][j]  = thirdQuarter[i][j];
                    break;
                }
                case 4:{
                    image[i + 128][j]  = fourthQuarter[i][j];
                    break;
                }

            }

            switch (order4){
                case 1:{
                    image[i + 128][j + 128]  = firstQuarter[i][j];
                    break;
                }
                case 2:{
                    image[i + 128][j + 128]  = secondQuarter[i][j];
                    break;
                }
                case 3:{
                    image[i + 128][j + 128]  = thirdQuarter[i][j];
                    break;
                }
                case 4:{
                    image[i + 128][j + 128]  = fourthQuarter[i][j];
                    break;
                }
            }

        }
    }
}

//--------------------------------------------------------
// Function responsible to blur the image
void blurImage(){
    int x,z;

    for (int i = 0; i < SIZE - 1; i++){
        for (int j = 0; j < SIZE - 1; j++){

            x = (int) image[i][j]+ (int) image[i][j+1]+(int) image[i][j-1]+(int) image[i-1][j]+(int) image[i-1][j+1]+(int) image[i-1][j-1]+(int) image[i+1][j]+(int) image[i+1][j-1]+(int) image[i+1][j+1];
            z = x / 9;

            image2[i][j] = z;
        }
    }
    for (int i = 0; i < SIZE; i++) {
        for (int j = 0; j < SIZE; j++) {
            image[i][j] = image2[i][j];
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
            cout << "Which filter do you like to apply on this photo?\n";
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
                Black_white();
                break;
            }
            case 2: {
                invertImage();
                break;
            }
            case 3: {
                MergeTwoImage();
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
                    else{
                        cout << "Invalid input";
                    }
                }
                switch (filter) {
                    case 1:
                        darkImage();
                        break;
                    case 2:
                        lightImage();
                        break;
                }
                break;
            }
            case 6:{
                rotateImage();
                break;
            }
            case 7: {
                Detect_edge();
                break;
            }
            case 8: {
                enlargeImage();
                break;
            }
            case 9: {
                shrinkImage();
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