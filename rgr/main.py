import matplotlib.pyplot as plt
import numpy as np


def ascii_coder(text):
    bits = []
    for s in text:
        code = ord(s)
        binary = format(code, "08b")
        for bit in binary:
            bits.append(int(bit))
    return bits


def crc(bits, gen):
    work_bits = bits.copy()
    M = len(gen) - 1

    for i in range(len(work_bits) - M):
        if work_bits[i] == 1:
            for j in range(len(gen)):
                work_bits[i + j] = work_bits[i + j] ^ gen[j]

    return work_bits[-M:]


def gold():
    x = [1, 0, 1, 0, 1]  
    y = [1, 1, 1, 0, 0]  
    bits = []
    for i in range(31):
        bit = x[4] ^ y[4]
        bits.append(bit)
        fx = x[3] ^ x[4]
        fy = y[1] ^ y[4]
        x = [fx] + x[:4]
        y = [fy] + y[:4]
    return bits


def find_start(received, gold_bits, N, packet_length):
    gold_samples = np.repeat(gold_bits, N)
    template = 2 * gold_samples - 1

    correlation = np.correlate(received, template, mode="valid") / len(template)
    correlation = correlation[:len(received) - packet_length + 1]

    return np.argmax(correlation)


def receive_bits(samples, N, bit_count):
    bits = []
    P = N / 2

    for i in range(bit_count):
        start = i * N
        symbol_samples = samples[start:start + N]

        if sum(symbol_samples) > P:
            bits.append(1)
        else:
            bits.append(0)

    return bits


def ascii_decoder(bits):
    text = ""

    for i in range(0, len(bits), 8):
        code = 0

        for bit in bits[i:i + 8]:
            code = code * 2 + bit
        text += chr(code)

    return text

def spectrum(samples, fs):
    length = len(samples)
    frequencies = np.fft.rfftfreq(length, d=1 / fs)
    mag = np.abs(np.fft.rfft(samples)) / length
    return frequencies, mag


def calculate_ber(data_bits, N, sigma, runs):
    bits = np.array(data_bits)
    noise_sigma = sigma / np.sqrt(N)
    errors = np.zeros(runs)

    for run in range(runs):
        noise = np.random.normal(0, noise_sigma, len(bits))
        received = bits + noise
        threshold = (np.max(received) + np.min(received)) / 2 
        decoded = received > threshold
        errors[run] = np.sum(decoded != bits)
    return np.sum(errors) / (runs * len(bits))

text = input("Имя Фамилия: ")

data_bits = ascii_coder(text)
L = len(data_bits)
print("Биты данных:", data_bits)
print("Кол-во бит:", L)

plt.stairs(data_bits)
plt.title("Имя и фамилия в ASCII")
plt.xlabel("Номер бита")
plt.ylabel("Значение бита")
plt.yticks([0, 1])
plt.show()

gen = [1, 0, 0, 1, 1, 1, 1, 1]
M = len(gen) - 1

crc_bits = crc(data_bits + [0] * M, gen)
data_with_crc = data_bits + crc_bits

print("CRC:", crc_bits)
print("Длина данных с CRC:", len(data_with_crc))

gold_bits = gold()
G = len(gold_bits)
packet = gold_bits + data_with_crc
print("Последовательность Голда:", gold_bits)
print("Длина пакета:", len(packet))
plt.figure()
plt.stairs(packet)
plt.title("Последовательность Голда, данные и CRC")
plt.xlabel("Номер бита")
plt.ylabel("Значение бита")
plt.yticks([0, 1])
plt.show()

N = 10
samples = np.repeat(packet, N)
K = len(samples)

print("Отсчётов на бит:", N)
print("Длина сигнала:", K, "отсчётов")

plt.figure()
plt.stairs(samples)
plt.title("Временные отсчёты передаваемого сигнала")
plt.xlabel("Номер отсчёта")
plt.ylabel("Амплитуда")
plt.yticks([0, 1])
plt.show()

signal = np.zeros(2 * K)
shift = int(input(f"Введите сдвиг от 0 до {K}: "))

while shift < 0 or shift > K:
    shift = int(input(f"Введите целое число от 0 до {K}: "))

signal[shift:shift + K] = samples

print("Начало пакета:", shift)
print("Длина массива:", len(signal), "отсчётов")

plt.figure()
plt.stairs(signal)
plt.title("Сигнал со сдвигом")
plt.xlabel("Номер отсчёта")
plt.ylabel("Амплитуда")
plt.yticks([0, 1])
plt.show()

sigma = float(input("Введите sigma: "))

while sigma < 0:
    sigma = float(input("Введите sigma больше или равное 0: "))

noise = np.random.normal(0, sigma, len(signal))
noisy_signal = signal + noise

plt.figure()
plt.plot(noisy_signal)
plt.title("Принятый сигнал с шумом")
plt.xlabel("Номер отсчёта")
plt.ylabel("Амплитуда")
plt.grid()
plt.show()

start = find_start(noisy_signal, gold_bits, N, K)
aligned_signal = noisy_signal[start:]

print("Найденное начало пакета:", start)

received_bits = receive_bits(aligned_signal, N, len(packet))

print("Принято битов:", len(received_bits))
print("Биты совпали:", received_bits == packet)
received_with_crc = received_bits[G:]
print("Длина после удаления Голда:", len(received_with_crc), "бит")

crc_remainder = crc(received_with_crc, gen)
crc_ok = crc_remainder == [0] * M

print("Остаток CRC:", crc_remainder)

if crc_ok:
    print("CRC: ошибок не обнаружено")
else:
    print("CRC: обнаружена ошибка")
    
if crc_ok:
    received_data = received_with_crc[:-M]
    decoded_text = ascii_decoder(received_data)
    print("Полученное сообщение:", decoded_text)
    
fs = 1000

f_tx, s_tx = spectrum(signal, fs)
f_rx, s_rx = spectrum(noisy_signal, fs)

plt.figure()
plt.plot(f_tx, s_tx, label="Переданный сигнал")
plt.plot(f_rx, s_rx, label="Принятый сигнал", alpha=0.7)
plt.title("Спектры переданного и принятого сигналов")
plt.xlabel("Частота, Гц")
plt.ylabel("Нормированный модуль ДПФ")
plt.legend()
plt.grid()

plt.figure()

for samples_per_bit in (N // 2, N, 2 * N):
    test_signal = np.repeat(packet, samples_per_bit)
    frequencies, mag = spectrum(test_signal, fs)
    plt.plot(frequencies, mag,
             label=f"{samples_per_bit} отсчётов на бит")

plt.title("Спектры при разной длительности бита")
plt.xlabel("Частота, Гц")
plt.ylabel("Нормированный модуль ДПФ")
plt.legend()
plt.grid()
plt.show()

runs = 10_000
sample_counts = range(1, 41)

plt.figure()

for sigma_ber in (0.5, 1, 1.5, 2):
    ber_values = []

    for n in sample_counts:
        ber = calculate_ber(data_bits, n, sigma_ber, runs)
        ber_values.append(ber)

    plt.plot(sample_counts, ber_values, marker=".", label=f"sigma = {sigma_ber:g}")

plt.title("Зависимость BER от числа отсчётов на бит NEW")
plt.xlabel("Число отсчётов на бит, N")
plt.ylabel("BER — доля ошибочных битов")
plt.xlim(1, 40)
plt.ylim(bottom=0)
plt.grid()
plt.legend()
plt.show()
