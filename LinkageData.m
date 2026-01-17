function [thetaS_exp, aveThetaLaunch_exp] = LinkageData(filename)
%LinkageData will import the experimental linkage data and overload the
%function to generate a plot of launch angles versus servo angles when the
%function is called with no outputs assigned
data = readmatrix(filename);
thetaS_exp = data(:, 1); 
thetaL_exp = data(:, 2:end); 
aveThetaLaunch_exp = mean(thetaL_exp, 2); 
if nargout == 0 
    plot (thetaS_exp, aveThetaLaunch_exp, 'o');
    title ("Cannon Fourbar Kinematics"); 
    xlabel ("Servomotor Angle [deg]");
    ylabel ("Launch Angle [deg]");
end
%Kenzie Coleman u1490880
end