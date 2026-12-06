class Keepmymic < Formula
  desc "Keeps Bluetooth headsets from hijacking the Mac microphone input"
  homepage "https://github.com/Zard-Studios/KeepMyMic"
  url "https://github.com/Zard-Studios/KeepMyMic/archive/refs/tags/v1.2.0.tar.gz"
  sha256 "286870b4910907bce8b51ddbe1b70cb1e07c73cdfc182a2d6750d7d7b21e5f83"
  license "MIT"

  depends_on :macos

  def install
    system "make", "PREFIX=#{prefix}"
    bin.install "keepmymic"
  end

  service do
    run [opt_bin/"keepmymic"]
    keep_alive true
    log_path var/"log/keepmymic.log"
    error_log_path var/"log/keepmymic.log"
    process_type :background
  end

  test do
    assert_match "keepmymic", shell_output("#{bin}/keepmymic --version")
  end
end
