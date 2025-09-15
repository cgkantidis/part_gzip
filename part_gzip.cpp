#include <array>
#include <cstdio>
#include <print>
#include <stdexcept>
#include <zlib.h>
#include <fstream>

namespace {
void
decompress_up_to_n_bytes(unsigned max_output_bytes, char const *infile, char const *outfile) {
  gzFile gzfile = gzopen(infile, "rb");
  if (gzfile == nullptr) {
    throw std::runtime_error("Failed to open gzip file");
  }

  std::ofstream output(outfile, std::ios_base::binary);
  static constexpr unsigned buf_size = 4096;
  std::array<unsigned char, buf_size> buf{};

  unsigned total_read = 0;
  while (total_read < max_output_bytes) {
    unsigned to_read = std::min(buf_size, max_output_bytes - total_read);
    int num_bytes = gzread(gzfile, buf.data(), to_read);
    if (num_bytes < 0) {
      int errnum{};
      const char *errmsg = gzerror(gzfile, &errnum);
      gzclose(gzfile);
      throw std::runtime_error(std::string("zlib error: ") + errmsg);
    }
    if (num_bytes == 0) {
      // EOF
      break;
    }
    output.write(reinterpret_cast<char *>(buf.data()), buf.size());
    total_read += static_cast<unsigned>(num_bytes);
  }

  gzclose(gzfile);
}
} // namespace

int main(int argc, char const *const *argv) {
  auto args = std::span(argv, static_cast<std::size_t>(argc));
  if (args.size() != 4) {
    std::println("usage: {} <num_bytes> <infile> <outfile>", args[0]);
    return 1;
  }

  std::string_view num_bytes = args[1];
  unsigned max_output_bytes{};
  auto [ptr, ec] = std::from_chars(num_bytes.begin(), num_bytes.end(), max_output_bytes);
  if (ec != std::errc()) {
    std::println("Couldn't parse this as number: \"{}\"", num_bytes);
    return 1;
  }

  try {
    decompress_up_to_n_bytes(max_output_bytes, args[2], args[3]);
  } catch (std::runtime_error const &err) {
    std::println("{}", err.what());
    return 1;
  }
  return 0;
}
