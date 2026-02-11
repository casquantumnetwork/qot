// Copyright 2022 Ant Group Co., Ltd.
//
// Licensed under the Apache License, Version 2.0 (the "License");
// you may not use this file except in compliance with the License.
// You may obtain a copy of the License at
//
//   http://www.apache.org/licenses/LICENSE-2.0
//
// Unless required by applicable law or agreed to in writing, software
// distributed under the License is distributed on an "AS IS" BASIS,
// WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
// See the License for the specific language governing permissions and
// limitations under the License.

#include "yacl/kernel/algorithms/base_ot.h"
#include "yacl/base/exception.h"

namespace yacl::crypto {
namespace {

std::unique_ptr<BaseOTInterface> GetOtInterface() {
#if defined(QOT_CLIENT_INTERFACE)
printf("GetOtInterface use[QOT]-----------\n");
      return std::make_unique<QotClientInterface>();
#elif defined(__linux__) && defined(__x86_64)
      // x86 asm ot does not support macOS
  printf("GetOtInterface use[X86AsmOt]-----------\n");
  return std::make_unique<X86AsmOtInterface>();
#else
  printf("GetOtInterface use[PortableOt]-----------\n");
  return std::make_unique<PortableOtInterface>();
#endif
}  // namespace
}
// Abstract class anchor
BaseOTInterface::~BaseOTInterface() = default;

void BaseOtRecv(const std::shared_ptr<link::Context>& ctx,
                const dynamic_bitset<>& choices,
                absl::Span<Block> recv_blocks) {
  YACL_ENFORCE_EQ(ctx->WorldSize(), 2u);
  YACL_ENFORCE_EQ(choices.size(), recv_blocks.size());
  YACL_ENFORCE(!choices.empty(), "empty choices");

  struct timespec timestart, timeend;
  double timeduring = 0;
  char szTemp[256] = {0};

  auto ot_interface = GetOtInterface();

  //printf("BaseOtRecv BEGIN-------------\n");
  clock_gettime(CLOCK_REALTIME, &timestart);
  ot_interface->Recv(ctx, choices, recv_blocks);
  clock_gettime(CLOCK_REALTIME, &timeend);
  //printf("BaseOtRecv END-------------\n");

  timeduring =
      ((double)timeend.tv_sec - (double)timestart.tv_sec) +
      ((double)timeend.tv_nsec - (double)timestart.tv_nsec) / 1000000000;
  sprintf(szTemp, "[%.04lf]", timeduring);
  printf("BaseOtRecv this [%ld] [%s] seconds------------\n", choices.size(),szTemp);
}

void BaseOtSend(const std::shared_ptr<link::Context>& ctx,
                absl::Span<std::array<Block, 2>> send_blocks) {
  YACL_ENFORCE(!send_blocks.empty(), "empty inputs");

  struct timespec timestart, timeend;
  double timeduring = 0;
  char szTemp[256] = {0};

  auto ot_interface = GetOtInterface();

  //printf("BaseOtSend BEGIN-------------\n");
  clock_gettime(CLOCK_REALTIME, &timestart);
  ot_interface->Send(ctx, send_blocks);
  clock_gettime(CLOCK_REALTIME, &timeend);
  //printf("BaseOtSend END-------------\n");

  timeduring =
      ((double)timeend.tv_sec - (double)timestart.tv_sec) +
      ((double)timeend.tv_nsec - (double)timestart.tv_nsec) / 1000000000;
  sprintf(szTemp, "[%.04lf]", timeduring);
  printf("BaseOtSend this [%ld] [%s] seconds------------\n", send_blocks.size(),szTemp);
}

}  // namespace yacl::crypto

