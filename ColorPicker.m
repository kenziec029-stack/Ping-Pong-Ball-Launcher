function [clickedRGB] = ColorPicker(testImage)
%will allow us to target things correctly in the competition Kenzie Coleman
%u1490880
figure; 
image(testImage);  
axis image; 
[clickedCol, clickedRow] = ginput(1);
clickedCol = round(clickedCol); 
clickedRow = round(clickedRow); 
R = testImage(clickedRow, clickedCol, 1); 
G = testImage(clickedRow, clickedCol, 2);
B = testImage(clickedRow, clickedCol, 3);
clickedRGB = [R, G, B]; 
end