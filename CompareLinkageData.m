function [SSE] = CompareLinkageData(params, L, thetaS_exp, thetaL_exp)
%CompareLinkageData
[thetaL] = ThetaLaunch(L, thetaS_exp, params); 
[SSE] = SumOfSquaredErrors(thetaL_exp, thetaL); 
%Kenzie Coleman u1490880
end