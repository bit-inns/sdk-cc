#include "sdk/crypto/sha/sha3.h"
#include "../check.h"
#include <algorithm>

int main() {
  using namespace sdk::crypto::sha;
  {
    auto input = hex_bytes("");
    input.push_back(0); // Keep a valid pointer for the empty message.
    const size_t len = input.size()-1;
    const auto expected = hex_bytes("a7ffc6f8bf1ed76651c14756a061d662f580ff4de43b49fa82d80a4b80f8434a");
    std::vector<uint8_t> out(expected.size());
    CHECK(sha3(sha3_set::sha3_256, out.data(), input.data(), len));
    CHECK(out == expected);
    keccak_ctx ctx{};
    CHECK(keccak_ctx_init(sha3_set::sha3_256, &ctx));
    for (size_t i = 0; i < len; ++i) CHECK(keccak_absorb(&ctx, input.data()+i, 1));
    CHECK(keccak_finalize(&ctx));
    CHECK(keccak_squeeze(&ctx, out.data(), 1));
    CHECK(keccak_squeeze(&ctx, out.data()+1, out.size()-1));
    CHECK(out == expected);
  }
  {
    auto input = hex_bytes("");
    input.push_back(0); // Keep a valid pointer for the empty message.
    const size_t len = input.size()-1;
    const auto expected = hex_bytes("a69f73cca23a9ac5c8b567dc185a756e97c982164fe25859e0d1dcc1475c80a615b2123af1f5f94c11e3e9402c3ac558f500199d95b6d3e301758586281dcd26");
    std::vector<uint8_t> out(expected.size());
    CHECK(sha3(sha3_set::sha3_512, out.data(), input.data(), len));
    CHECK(out == expected);
    keccak_ctx ctx{};
    CHECK(keccak_ctx_init(sha3_set::sha3_512, &ctx));
    for (size_t i = 0; i < len; ++i) CHECK(keccak_absorb(&ctx, input.data()+i, 1));
    CHECK(keccak_finalize(&ctx));
    CHECK(keccak_squeeze(&ctx, out.data(), 1));
    CHECK(keccak_squeeze(&ctx, out.data()+1, out.size()-1));
    CHECK(out == expected);
  }
  {
    auto input = hex_bytes(""); input.push_back(0);
    const auto expected = hex_bytes("7f9c2ba4e88f827d616045507605853ed73b8093f6efbc88eb1a6eacfa66ef263cb1eea988004b93103cfb0aeefd2a686e01fa4a58e8a3639ca8a1e3f9ae57e235b8cc873c23dc62b8d260169afa2f75ab916a58d974918835d25e6a435085b2badfd6dfaac359a5efbb7bcc4b59d538df9a04302e10c8bc1cbf1a0b3a5120ea17cda7cfad765f5623474d368ccca8af0007cd9f5e4c849f167a580b14aabdefaee7eef47cb0fca9767be1fda69419dfb927e9df07348b196691abaeb580b32def58538b8d23f877");
    std::vector<uint8_t> out(expected.size());
    CHECK(shake(shake_set::shake128, out.data(), out.size(), input.data(), input.size()-1));
    CHECK(out == expected);
    keccak_ctx ctx{};
    CHECK(keccak_ctx_init(shake_set::shake128, &ctx));
    CHECK(keccak_absorb_at_once(&ctx, input.data(), input.size()-1));
    CHECK(keccak_squeeze_blocks(&ctx, out.data(), 1));
    const size_t rate = ctx.r_;
    CHECK(keccak_squeeze(&ctx, out.data()+rate, 3));
    CHECK(keccak_squeeze(&ctx, out.data()+rate+3, out.size()-rate-3));
    CHECK(out == expected);
  }
  {
    auto input = hex_bytes(""); input.push_back(0);
    const auto expected = hex_bytes("46b9dd2b0ba88d13233b3feb743eeb243fcd52ea62b81b82b50c27646ed5762fd75dc4ddd8c0f200cb05019d67b592f6fc821c49479ab48640292eacb3b7c4be141e96616fb13957692cc7edd0b45ae3dc07223c8e92937bef84bc0eab862853349ec75546f58fb7c2775c38462c5010d846c185c15111e595522a6bcd16cf86f3d122109e3b1fdd943b6aec468a2d621a7c06c6a957c62b54dafc3be87567d677231395f6147293b68ceab7a9e0c58d864e8efde4e1b9a46cbe854713672f5caaae314ed9083dab");
    std::vector<uint8_t> out(expected.size());
    CHECK(shake(shake_set::shake256, out.data(), out.size(), input.data(), input.size()-1));
    CHECK(out == expected);
    keccak_ctx ctx{};
    CHECK(keccak_ctx_init(shake_set::shake256, &ctx));
    CHECK(keccak_absorb_at_once(&ctx, input.data(), input.size()-1));
    CHECK(keccak_squeeze_blocks(&ctx, out.data(), 1));
    const size_t rate = ctx.r_;
    CHECK(keccak_squeeze(&ctx, out.data()+rate, 3));
    CHECK(keccak_squeeze(&ctx, out.data()+rate+3, out.size()-rate-3));
    CHECK(out == expected);
  }
  {
    auto input = hex_bytes("616263");
    input.push_back(0); // Keep a valid pointer for the empty message.
    const size_t len = input.size()-1;
    const auto expected = hex_bytes("3a985da74fe225b2045c172d6bd390bd855f086e3e9d525b46bfe24511431532");
    std::vector<uint8_t> out(expected.size());
    CHECK(sha3(sha3_set::sha3_256, out.data(), input.data(), len));
    CHECK(out == expected);
    keccak_ctx ctx{};
    CHECK(keccak_ctx_init(sha3_set::sha3_256, &ctx));
    for (size_t i = 0; i < len; ++i) CHECK(keccak_absorb(&ctx, input.data()+i, 1));
    CHECK(keccak_finalize(&ctx));
    CHECK(keccak_squeeze(&ctx, out.data(), 1));
    CHECK(keccak_squeeze(&ctx, out.data()+1, out.size()-1));
    CHECK(out == expected);
  }
  {
    auto input = hex_bytes("616263");
    input.push_back(0); // Keep a valid pointer for the empty message.
    const size_t len = input.size()-1;
    const auto expected = hex_bytes("b751850b1a57168a5693cd924b6b096e08f621827444f70d884f5d0240d2712e10e116e9192af3c91a7ec57647e3934057340b4cf408d5a56592f8274eec53f0");
    std::vector<uint8_t> out(expected.size());
    CHECK(sha3(sha3_set::sha3_512, out.data(), input.data(), len));
    CHECK(out == expected);
    keccak_ctx ctx{};
    CHECK(keccak_ctx_init(sha3_set::sha3_512, &ctx));
    for (size_t i = 0; i < len; ++i) CHECK(keccak_absorb(&ctx, input.data()+i, 1));
    CHECK(keccak_finalize(&ctx));
    CHECK(keccak_squeeze(&ctx, out.data(), 1));
    CHECK(keccak_squeeze(&ctx, out.data()+1, out.size()-1));
    CHECK(out == expected);
  }
  {
    auto input = hex_bytes("616263"); input.push_back(0);
    const auto expected = hex_bytes("5881092dd818bf5cf8a3ddb793fbcba74097d5c526a6d35f97b83351940f2cc844c50af32acd3f2cdd066568706f509bc1bdde58295dae3f891a9a0fca5783789a41f8611214ce612394df286a62d1a2252aa94db9c538956c717dc2bed4f232a0294c857c730aa16067ac1062f1201fb0d377cfb9cde4c63599b27f3462bba4a0ed296c801f9ff7f57302bb3076ee145f97a32ae68e76ab66c48d51675bd49acc29082f5647584e6aa01b3f5af057805f973ff8ecb8b226ac32ada6f01c1fcd4818cb006aa5b4cd");
    std::vector<uint8_t> out(expected.size());
    CHECK(shake(shake_set::shake128, out.data(), out.size(), input.data(), input.size()-1));
    CHECK(out == expected);
    keccak_ctx ctx{};
    CHECK(keccak_ctx_init(shake_set::shake128, &ctx));
    CHECK(keccak_absorb_at_once(&ctx, input.data(), input.size()-1));
    CHECK(keccak_squeeze_blocks(&ctx, out.data(), 1));
    const size_t rate = ctx.r_;
    CHECK(keccak_squeeze(&ctx, out.data()+rate, 3));
    CHECK(keccak_squeeze(&ctx, out.data()+rate+3, out.size()-rate-3));
    CHECK(out == expected);
  }
  {
    auto input = hex_bytes("616263"); input.push_back(0);
    const auto expected = hex_bytes("483366601360a8771c6863080cc4114d8db44530f8f1e1ee4f94ea37e78b5739d5a15bef186a5386c75744c0527e1faa9f8726e462a12a4feb06bd8801e751e41385141204f329979fd3047a13c5657724ada64d2470157b3cdc288620944d78dbcddbd912993f0913f164fb2ce95131a2d09a3e6d51cbfc622720d7a75c6334e8a2d7ec71a7cc29cf0ea610eeff1a588290a53000faa79932becec0bd3cd0b33a7e5d397fed1ada9442b99903f4dcfd8559ed3950faf40fe6f3b5d710ed3b677513771af6bfe119");
    std::vector<uint8_t> out(expected.size());
    CHECK(shake(shake_set::shake256, out.data(), out.size(), input.data(), input.size()-1));
    CHECK(out == expected);
    keccak_ctx ctx{};
    CHECK(keccak_ctx_init(shake_set::shake256, &ctx));
    CHECK(keccak_absorb_at_once(&ctx, input.data(), input.size()-1));
    CHECK(keccak_squeeze_blocks(&ctx, out.data(), 1));
    const size_t rate = ctx.r_;
    CHECK(keccak_squeeze(&ctx, out.data()+rate, 3));
    CHECK(keccak_squeeze(&ctx, out.data()+rate+3, out.size()-rate-3));
    CHECK(out == expected);
  }
  {
    auto input = hex_bytes("000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9fa0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebfc0c1c2c3c4c5c6c7c8c9cacbcccdcecfd0d1d2d3d4d5d6d7d8d9dadbdcdddedfe0e1e2e3e4e5e6e7e8e9eaebecedeeeff0f1f2f3f4f5f6f7f8f9fafbfcfdfeff000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f");
    input.push_back(0); // Keep a valid pointer for the empty message.
    const size_t len = input.size()-1;
    const auto expected = hex_bytes("bd9228e4e5a39fc74704c4ab95d6f4abd135a122ea3ccc58dbae80400ad753a2");
    std::vector<uint8_t> out(expected.size());
    CHECK(sha3(sha3_set::sha3_256, out.data(), input.data(), len));
    CHECK(out == expected);
    keccak_ctx ctx{};
    CHECK(keccak_ctx_init(sha3_set::sha3_256, &ctx));
    for (size_t i = 0; i < len; ++i) CHECK(keccak_absorb(&ctx, input.data()+i, 1));
    CHECK(keccak_finalize(&ctx));
    CHECK(keccak_squeeze(&ctx, out.data(), 1));
    CHECK(keccak_squeeze(&ctx, out.data()+1, out.size()-1));
    CHECK(out == expected);
  }
  {
    auto input = hex_bytes("000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9fa0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebfc0c1c2c3c4c5c6c7c8c9cacbcccdcecfd0d1d2d3d4d5d6d7d8d9dadbdcdddedfe0e1e2e3e4e5e6e7e8e9eaebecedeeeff0f1f2f3f4f5f6f7f8f9fafbfcfdfeff000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f");
    input.push_back(0); // Keep a valid pointer for the empty message.
    const size_t len = input.size()-1;
    const auto expected = hex_bytes("c5bbc53dec31c36031916ca1270a340baee568c719e682610712160d98fb359ad0dc7defec83058e565145b13b90d08fa5c1f4bed1d35a9e6c5569acca2ab946");
    std::vector<uint8_t> out(expected.size());
    CHECK(sha3(sha3_set::sha3_512, out.data(), input.data(), len));
    CHECK(out == expected);
    keccak_ctx ctx{};
    CHECK(keccak_ctx_init(sha3_set::sha3_512, &ctx));
    for (size_t i = 0; i < len; ++i) CHECK(keccak_absorb(&ctx, input.data()+i, 1));
    CHECK(keccak_finalize(&ctx));
    CHECK(keccak_squeeze(&ctx, out.data(), 1));
    CHECK(keccak_squeeze(&ctx, out.data()+1, out.size()-1));
    CHECK(out == expected);
  }
  {
    auto input = hex_bytes("000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9fa0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebfc0c1c2c3c4c5c6c7c8c9cacbcccdcecfd0d1d2d3d4d5d6d7d8d9dadbdcdddedfe0e1e2e3e4e5e6e7e8e9eaebecedeeeff0f1f2f3f4f5f6f7f8f9fafbfcfdfeff000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f"); input.push_back(0);
    const auto expected = hex_bytes("78ea99f6c302ebae04dd2d2cf5b2c1014db0407049c278b2fffcd2c77700ac4e13ca69ac45f7099ccdf660b10757f4b6e9e094d596140b94af52bb68ca2bed58116a86ebb097e1aaa6bccda125a0a871a086238046b36b0dbcc362a1f27c9da0590ec73bc45ccd1cb6b98c47039614343d7957ac249d661cd95ecc7c9416feadbc40aec9258777f1a092e9d00b6946e4665f5c42346a13b8b43ef9d3f8ec0f3517c2693039d8631ed19886a0ada69e343594f5d991788eb07e93ef559541a5ca3de2b71d2a252062");
    std::vector<uint8_t> out(expected.size());
    CHECK(shake(shake_set::shake128, out.data(), out.size(), input.data(), input.size()-1));
    CHECK(out == expected);
    keccak_ctx ctx{};
    CHECK(keccak_ctx_init(shake_set::shake128, &ctx));
    CHECK(keccak_absorb_at_once(&ctx, input.data(), input.size()-1));
    CHECK(keccak_squeeze_blocks(&ctx, out.data(), 1));
    const size_t rate = ctx.r_;
    CHECK(keccak_squeeze(&ctx, out.data()+rate, 3));
    CHECK(keccak_squeeze(&ctx, out.data()+rate+3, out.size()-rate-3));
    CHECK(out == expected);
  }
  {
    auto input = hex_bytes("000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f909192939495969798999a9b9c9d9e9fa0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebfc0c1c2c3c4c5c6c7c8c9cacbcccdcecfd0d1d2d3d4d5d6d7d8d9dadbdcdddedfe0e1e2e3e4e5e6e7e8e9eaebecedeeeff0f1f2f3f4f5f6f7f8f9fafbfcfdfeff000102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f404142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f606162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f808182838485868788898a8b8c8d8e8f"); input.push_back(0);
    const auto expected = hex_bytes("ce2a2bf12d17950dc039cc7c18f51edd6e36fc54a0a1af1a425387fd09d9cda09cbf0b713d4b6f2fdb48f00ba16d58b2c87facd14f4ce85e547a39997f14fa7a3f8f720add97803aadeb8212757fce5879217c49ab7ca6f35691c611a521caad4a7a23453ae82a126e8f3521ea5e5527c7bd945c398694ccb215d05262e99bf65c7fc8a08e8163ae6a328b3b2b6b57f3f1f80ac3c8f298d2102e6c5ac5849ca70281340776e8469374dbb2268f43b221c562404c0e3dc6806c675fede9379548c8129434469adfa0");
    std::vector<uint8_t> out(expected.size());
    CHECK(shake(shake_set::shake256, out.data(), out.size(), input.data(), input.size()-1));
    CHECK(out == expected);
    keccak_ctx ctx{};
    CHECK(keccak_ctx_init(shake_set::shake256, &ctx));
    CHECK(keccak_absorb_at_once(&ctx, input.data(), input.size()-1));
    CHECK(keccak_squeeze_blocks(&ctx, out.data(), 1));
    const size_t rate = ctx.r_;
    CHECK(keccak_squeeze(&ctx, out.data()+rate, 3));
    CHECK(keccak_squeeze(&ctx, out.data()+rate+3, out.size()-rate-3));
    CHECK(out == expected);
  }
  uint8_t byte = 0;
  keccak_ctx ctx{};
  CHECK(!keccak_ctx_init(sha3_set::sha3_256, nullptr));
  CHECK(!keccak_ctx_init(static_cast<sha3_set>(99), &ctx));
  CHECK(!keccak_ctx_init(static_cast<shake_set>(99), &ctx));
  CHECK(keccak_ctx_init(sha3_set::sha3_256, &ctx));
  CHECK(!keccak_absorb(&ctx, nullptr, 1));
  CHECK(!keccak_absorb(nullptr, &byte, 1));
  CHECK(!keccak_finalize(nullptr));
  CHECK(!keccak_squeeze(&ctx, nullptr, 1));
  CHECK(!keccak_squeeze(nullptr, &byte, 1));
  CHECK(!keccak_absorb_at_once(&ctx, nullptr, 1));
  CHECK(!keccak_squeeze_blocks(&ctx, nullptr, 1));
  CHECK(!sha3(static_cast<sha3_set>(99), &byte, &byte, 1));
  CHECK(!sha3(sha3_set::sha3_256, nullptr, &byte, 1));
  CHECK(!sha3(sha3_set::sha3_256, &byte, nullptr, 1));
  CHECK(!shake(static_cast<shake_set>(99), &byte, 1, &byte, 1));
  CHECK(!shake(shake_set::shake128, nullptr, 1, &byte, 1));
  CHECK(!shake(shake_set::shake128, &byte, 1, nullptr, 1));
}
