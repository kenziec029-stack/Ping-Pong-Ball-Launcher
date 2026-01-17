function [SSE] = SumOfSquaredErrors(x, y)
%UNTITLED Summary of this function goes here
%   Detailed explanation goes here
SSE = sum((x-y).^2);
end