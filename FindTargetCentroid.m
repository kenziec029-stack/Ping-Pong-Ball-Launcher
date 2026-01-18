function [centroidRow, centroidCol, modImage] = FindTargetCentroid(testImage, colorKey)
%Kenzie Coleman u1490880 
%new code here 
keyedLayerNumber = find(rem(colorKey, 3) ==0) 
keyedLayer = testImage(:, :, keyedLayerNumber); 
logArray = rem(keyedLayer, 2) == 0;
[matchRows, matchCols] = find(logArray == 1);
firstMatchRow = matchRows(1); 
firstMatchCol = matchCols(1); 
[rows, cols, colors] = size(testImage); 

for c = firstMatchCol:cols 
    if logArray(firstMatchRow, c+1) == 0
        break; 
    end 
end 
lastMatchCol = c; 
for r = firstMatchRow:rows
    if logArray(r+1, firstMatchCol) == 0
        break; 
    end 
end 
lastMatchRow = r;

centroidRow = (firstMatchRow + lastMatchRow)./2; 
centroidCol = (firstMatchCol + lastMatchCol)./2; 

modImage = testImage; 
modImage(firstMatchRow:lastMatchRow, firstMatchCol:lastMatchCol, :) = 151;

end