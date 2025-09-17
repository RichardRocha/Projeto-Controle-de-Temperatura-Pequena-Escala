clc;            % Limpa tela
clear;          % Limpa variáveis
close all;      % Fecha figuras

pkg load control  % Biblioteca de controle no Octave

% Parâmetros do sistema
K = -10;        % ganho da planta (efeito do resfriamento)
tau = 30;       % constante de tempo
Kp = 0.2;       % ganho proporcional

% Função de transferência da planta G(s) = K / (tau*s + 1)
numG = [K];
denG = [tau 1];
G = tf(numG, denG);

% Controlador proporcional C(s) = Kp
C = tf([Kp], [1]);

% Malha aberta L(s) = C(s)*G(s)
L = series(C, G);

% Malha fechada T(s) = L(s) / (1 + L(s))
T = feedback(L, 1);

% Mostra a função de transferência final
disp("Função de transferência em malha fechada:");
T

% Resposta ao degrau
figure;
step(T);
title("Resposta ao Degrau - Sistema em Malha Fechada");
grid on;