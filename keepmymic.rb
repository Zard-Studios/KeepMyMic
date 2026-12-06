class Keepmymic < Formula
  desc "Keeps Bluetooth headsets from hijacking the Mac microphone input"
  homepage "https://github.com/Zard-Studios/KeepMyMic"
  url "https://github.com/Zard-Studios/KeepMyMic/archive/refs/tags/v1.3.0.tar.gz"
  sha256 "a8c4634c3a39d6e448643136924fee24d47abd401b83f6e4b9ecdfd40b6661ba"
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
