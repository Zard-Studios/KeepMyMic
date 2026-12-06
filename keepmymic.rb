class Keepmymic < Formula
  desc "Keeps Bluetooth headsets from hijacking the Mac microphone input"
  homepage "https://github.com/Zard-Studios/KeepMyMic"
  url "https://github.com/Zard-Studios/KeepMyMic/archive/refs/tags/v1.1.0.tar.gz"
  sha256 "2646820059055b592cdd85b345b7bc552e029b5dd8e1ce84e955c3f2611383a9"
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
