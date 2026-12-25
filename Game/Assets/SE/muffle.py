import wave, math

def muffle(src, dst, cutoff):
    with wave.open(src, "rb") as w:
        p = w.getparams()
        raw = w.readframes(p.nframes)
    n, ch = p.sampwidth, p.nchannels
    assert n in (2, 3), "16bitか24bitのWAVにしてください"
    data = [int.from_bytes(raw[i:i+n], "little", signed=True) for i in range(0, len(raw), n)]
    peak = max(map(abs, data)) or 1

    # ローパスフィルタ（高い音を削る）
    w0 = 2 * math.pi * cutoff / p.framerate
    alpha, c = math.sin(w0) / (2 * 0.707), math.cos(w0)
    b0 = (1 - c) / 2 / (1 + alpha)
    b1, b2 = 2 * b0, b0
    a1, a2 = -2 * c / (1 + alpha), (1 - alpha) / (1 + alpha)
    for _ in range(2):  # 2回かけて強めにこもらせる
        for k in range(ch):
            x1 = x2 = y1 = y2 = 0.0
            for i in range(k, len(data), ch):
                x = data[i]
                y = b0*x + b1*x1 + b2*x2 - a1*y1 - a2*y2
                x2, x1, y2, y1 = x1, x, y1, y
                data[i] = y

    gain = peak * 0.9 / (max(map(abs, data)) or 1)  # 下がった音量を戻す
    out = b"".join(int(v * gain).to_bytes(n, "little", signed=True) for v in data)
    with wave.open(dst, "wb") as w:
        w.setparams(p)
        w.writeframes(out)

muffle("KnockSE.wav", "KnockMuffledSE.wav", 600)
muffle("ScratchSE.wav", "ScratchMuffledSE.wav", 1200)