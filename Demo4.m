% Kenzie Coleman and Emma Weber
%Lab section 006, section 13
%Demo 3 script
clear, clc, close all

%% image processing
testImage = imread('S25_PP_A2.bmp'); 
disp("click on Mater to get color information")
[materRGB] = ColorPicker(testImage)
colorKey = materRGB; 
[centroidRow, centroidCol, modImage] = FindTargetCentroid(testImage, colorKey);
[centroidRowVec, centroidColVec, imageArray] = FindAllTargetCentroids(testImage, colorKey);
centroidRowVec;
centroidColVec;
figure;
image(imageArray); 
hold on
plot(centroidColVec, centroidRowVec, 'wx');
drawnow; 
stripeNum = centroidRowVec./10
xTargetm = (450 + centroidColVec) ./ 1000


array = [stripeNum ; xTargetm]';
array = sortrows(array, -1);
stripeNum = (array(:, 1))';
stripeNum = ([stripeNum(end), stripeNum(1:end-1)]);
xTargetm = (array(:, 2))';
xTargetm = ([xTargetm(end), xTargetm(1:end-1)]);



%%

% serial communication setup
RomeoCOM = serialport('COM4', 9600) %port may need to be changed depending on computer
endCheck = "done";
dataCheck = "Ready for data";

% key press detection setup
kbhit('init');
key = char(0);
prevKey = key;

while(1) %infinite scanning loop
    % key press detection
    prevKey = key;
    key = kbhit;
    pause(1/6000)
    if key == 'q' 
        disp('MATLAB aborting') 
        break 
    elseif key ~= char(0)
         disp('sending letter to Arduino')
         write(RomeoCOM, key, "uint8")
    end
    % serial communication
    if RomeoCOM.NumBytesAvailable > 0   
        message = readline(RomeoCOM);
        message = erase(message,sprintf('\r'));
        % if Romeo sends special done message, break out of scanning loop
        if strcmp(message, endCheck) == 1
            break
            % if Romeo sends special get data message, send data, etc.
        elseif strcmp(message, dataCheck) == 1
            %send data to romeo and receive messages back
            disp('sending data to Romeo')
            for (target = 1:6)
            %try sending an integer value as a string to Romeo
            out1 = sprintf('%d', stripeNum(target)); 
            writeline(RomeoCOM, out1)
            out2 = sprintf('%.3f', xTargetm(target)); 
            writeline(RomeoCOM, out2)
            message = readline(RomeoCOM);
            message = erase(message,sprintf('\r'));
            disp(message)
            end
        else %not a special message 
        disp(message)
        end
    end
end

clear RomeoCOM
kbhit('stop'); 
