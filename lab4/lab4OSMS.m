clear;
clc;
close all;

N = 31;

x1 = 21;
y1 = 28;
x2 = 22;
y2 = 23;
fprintf('Первая последовательность Голда\n');
seq1 = goldSeq(x1, y1, N);
fprintf('\nВторая последовательность Голда\n');
seq2 = goldSeq(x2, y2, N);
fprintf('\nПоследовательность 1: ');
fprintf('%d', seq1);
fprintf('\nПоследовательность 2: ');
fprintf('%d', seq2);
fprintf('\n');
a = 2 * seq1 - 1;
b = 2 * seq2 - 1;

Rauto = zeros(1, N);
Rcross = zeros(1, N);

for k = 0:N-1
    Rauto(k+1) = sum(a .* circshift(a, -k)) / N;
    Rcross(k+1) = sum(a .* circshift(b, -k)) / N;
end

[rxx, lags] = xcorr([a a], a);
RautoX = rxx(lags >= 0 & lags < N) / N;
[rxy, lags] = xcorr([b b], a);
RcrossX = rxy(lags >= 0 & lags < N) / N;
[acf, acfLags] = autocorr(a(:), 'NumLags', N-1);
acf = acf(:)';
fprintf('\nАвтокорреляция последовательности 1\n\n');
fprintf('Сдвиг |');

for j = 1:N
    fprintf(' b%-2d |', j);
end
fprintf(' R(k)\n');
for k = 0:N-1
    shifted = circshift(seq1, -k);
    fprintf('%5d |', k);
    for j = 1:N
        fprintf('%4d |', shifted(j));
    end
    fprintf(' %8.4f\n', Rauto(k+1));
end

fprintf('\nВзаимная корреляция последовательностей 1 и 2\n');
fprintf('Сдвиг | R(k)\n');
for k = 0:N-1
    fprintf('%5d | %8.4f\n', k, Rcross(k+1));
end
fprintf('Корреляция при нулевом сдвиге: %.4f\n', Rcross(1));
fprintf('\nСравнение автокорреляции\n');
fprintf('Сдвиг | Циклическая | xcorr | autocorr\n');
for k = 0:N-1
    fprintf('%5d | %11.4f | %7.4f | %8.4f\n', ...
        k, Rauto(k+1), RautoX(k+1), acf(k+1));
end
fprintf('\nМаксимальное расхождение циклической корреляции и xcorr: %.6f\n', ...
    max(abs(Rauto - RautoX)));
fprintf('Максимальное расхождение с autocorr: %.6f\n', ...
    max(abs(Rauto - acf)));
fprintf('\nСравнение взаимной корреляции\n');
fprintf('Максимальное расхождение циклической корреляции и xcorr: %.6f\n', ...
    max(abs(Rcross - RcrossX)));
figure;
stem(0:N-1, RautoX, 'filled');

grid on;
xlabel('Задержка (lag)');
ylabel('R(k)');
title('Автокорреляция последовательности Голда');
figure;
stem(acfLags, acf, 'filled');

grid on;
xlabel('Задержка (lag)');
ylabel('R(k)');
title('Автокорреляция MATLAB autocorr()');

function seq = goldSeq(xdec, ydec, N)
    x = dec2bin(xdec, 5) - '0';
    y = dec2bin(ydec, 5) - '0';
    seq = zeros(1, N);
    fprintf('| Такт |   X   | fbx |   Y   | fby | Выход |\n');
    for t = 1:N
        bit = xor(x(5), y(5));
        fx = xor(x(4), x(5));
        fy = xor(y(2), y(5));
        seq(t) = bit;
        fprintf('| %4d | %s | %3d | %s | %3d | %5d |\n', ...
            t, sprintf('%d', x), fx, sprintf('%d', y), fy, bit);

        x = [fx, x(1:4)];
        y = [fy, y(1:4)];

    end

end
