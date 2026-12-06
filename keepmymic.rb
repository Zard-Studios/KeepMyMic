class Keepmymic < Formula
  desc "Keeps Bluetooth headsets from hijacking the Mac microphone input"
  homepage "https://github.com/Zard-Studios/KeepMyMic"
  url "https://github.com/Zard-Studios/KeepMyMic/archive/refs/tags/v1.0.0.tar.gz"
  sha256 "REPLACE_AFTER_RELEASE"
  license "MIT"

  depends_on :macos

  def install
    system "make", "PREFIX=#{prefix}"
    bin.install "keepmymic"
  end

  service do
    run [opt_bin/"keepmymic"]
    keep_alive true
    process_type :background
  end

  test do
    assert_match "keepmymic", shell_output("#{bin}/keepmymic --version")
  end
end
