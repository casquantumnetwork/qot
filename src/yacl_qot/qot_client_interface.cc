
#include "yacl/crypto/rand/rand.h"
#include "yacl/kernel/algorithms/qot_client_interface.h"
#include "qot_client_api.h"

#include <vector>

namespace yacl::crypto
{
	    void GetLocalTime(char *szlog)
    {
	    char szTime[256]={0};
	
        // 毫秒
        struct timeval objTimeval;
        gettimeofday(&objTimeval, NULL);

        struct tm newtm;
        localtime_r(&objTimeval.tv_sec, &newtm);


        sprintf(szTime, "%04d-%02d-%02d %02d:%02d:%02d.%03ld   ", (newtm.tm_year + 1900), (newtm.tm_mon + 1), newtm.tm_mday, newtm.tm_hour, newtm.tm_min, newtm.tm_sec, objTimeval.tv_usec / 1000);
	printf(szTime);
	printf(szlog);
	printf("\n");
     }

  QotClientInterface::QotClientInterface()
  {
  }

  QotClientInterface::~QotClientInterface(){

  };

  void QotClientInterface::Recv(const std::shared_ptr<link::Context> &ctx,
                                const dynamic_bitset<uint128_t> &choices,
                                absl::Span<Block> recv_blocks)
  {

	GetLocalTime("Recv Start");

    const size_t kNumOt = choices.size();
    QOT_SERVER_CONNET_MSG st;
    memset(&st, 0x00, sizeof(QOT_SERVER_CONNET_MSG));
    if (qot_client_config_parse(NULL, false, st.szIP, &st.u32Port, &st.u32ServerID) != QOT_CLIENT_OK)
    {
      YACL_THROW("QotClientInterface::Recv-ot: qot_client_config_parse failed");
    }
    st.u32MsgID = static_cast<uint32_t>(SecureRandU64());
    uint32_t u32temp = 0;
    uint8_t au8Data[8] = {0};
    u32temp = htonl(st.u32ServerID);
    memcpy(au8Data, &u32temp, sizeof(uint32_t));
    u32temp = htonl(st.u32MsgID);
    memcpy(au8Data + sizeof(uint32_t), &u32temp, sizeof(uint32_t));
 GetLocalTime("Recv MsgID");
    // 发送本端节点ID，MSG_ID
    ctx->SendAsync(ctx->NextRank(), au8Data, "BASE_OT_QOT_CLIENT:BOB_MSG");

    auto buffer = ctx->Recv(ctx->NextRank(), "BASE_OT_QOT_CLIENT:ALICE_MSG");
    YACL_ENFORCE_EQ(buffer.size(), static_cast<int64_t>(sizeof(int32_t)));
    memcpy(&u32temp, buffer.data(), buffer.size());
    st.u32PeerQotID = ntohl(u32temp);
    st.u32GroupCount = choices.size();
    st.u32GroupLen = sizeof(Block);
 GetLocalTime("Recv Msgid end");

    std::vector<uint8_t> vecSelect;
    vecSelect.resize(kNumOt);
    for (size_t i = 0; i < kNumOt; i++)
    {
      vecSelect[i] = (unsigned char)choices[i];
    }

    std::vector<uint8_t> vec;
    vec.resize(kNumOt * sizeof(Block));
    size_t leftNumOt = kNumOt;
    size_t count = 0;
    while (leftNumOt > ROT_ONLINE_MAX_GROUP_COUNT)
    {
      st.u32MsgID++;
      st.u32GroupCount = ROT_ONLINE_MAX_GROUP_COUNT;
      if (qot_client_recv(st, vecSelect.data() + count * ROT_ONLINE_MAX_GROUP_COUNT, vec.data() + count * ROT_ONLINE_MAX_GROUP_COUNT * sizeof(Block)) != QOT_CLIENT_OK)
      {
        YACL_THROW("QotClientInterface::Recv-ot: qot_client_recv failed");
      }
      leftNumOt = leftNumOt - ROT_ONLINE_MAX_GROUP_COUNT;
      count++;
    }

    if (leftNumOt)
    {
      st.u32MsgID++;
      st.u32GroupCount = leftNumOt;
      if (qot_client_recv(st, vecSelect.data() + count * ROT_ONLINE_MAX_GROUP_COUNT, vec.data() + count * ROT_ONLINE_MAX_GROUP_COUNT * sizeof(Block)) != QOT_CLIENT_OK)
      {
        YACL_THROW("QotClientInterface::Recv-ot: qot_client_recv failed");
      }
    }

    for (size_t i = 0; i < kNumOt; i++)
    {
      memcpy(&recv_blocks[i], vec.data() + i * sizeof(Block), sizeof(Block));
    }
     GetLocalTime("Recv end");
  }

  void QotClientInterface::Send(const std::shared_ptr<link::Context> &ctx,
                                absl::Span<std::array<Block, 2>> send_blocks)
  {
	   GetLocalTime("Send Start");
    const size_t kNumOt = send_blocks.size();

    QOT_SERVER_CONNET_MSG st;
    memset(&st, 0x00, sizeof(QOT_SERVER_CONNET_MSG));
    if (qot_client_config_parse(NULL, true, st.szIP, &st.u32Port, &st.u32ServerID) != QOT_CLIENT_OK)
    {
      YACL_THROW("QotClientInterface::Send-ot: qot_client_config_parse failed");
    }

    uint32_t u32temp = 0;
    uint8_t au8Data[4] = {0};
    u32temp = htonl(st.u32ServerID);
    memcpy(au8Data, &u32temp, sizeof(uint32_t));
 GetLocalTime("Send MsgId");

    // 发送本端节点ID
    ctx->SendAsync(ctx->NextRank(), au8Data, "BASE_OT_QOT_CLIENT:ALICE_MSG");
    // 接收对端节点ID ，MSG_ID
    auto buffer = ctx->Recv(ctx->NextRank(), "BASE_OT_QOT_CLIENT:BOB_MSG");
    YACL_ENFORCE_EQ(buffer.size(), static_cast<int64_t>(sizeof(int32_t) * 2));
    memcpy(&u32temp, buffer.data(), sizeof(int32_t));
    st.u32PeerQotID = ntohl(u32temp);
    memcpy(&u32temp, (uint8_t *)buffer.data() + sizeof(int32_t), sizeof(int32_t));
    st.u32MsgID = ntohl(u32temp);

     GetLocalTime("Send MsgId end");
    st.u32GroupCount = send_blocks.size();
    st.u32GroupLen = sizeof(Block);

    std::vector<uint8_t> vec1 = SecureRandBytes(kNumOt * sizeof(Block));
    std::vector<uint8_t> vec2 = SecureRandBytes(kNumOt * sizeof(Block));
    size_t leftNumOt = kNumOt;
    size_t count = 0;
    while (leftNumOt > ROT_ONLINE_MAX_GROUP_COUNT)
    {
      st.u32MsgID++;
      st.u32GroupCount = ROT_ONLINE_MAX_GROUP_COUNT;

      if (qot_client_send(st, vec1.data() + count * ROT_ONLINE_MAX_GROUP_COUNT * sizeof(Block), vec2.data() + count * ROT_ONLINE_MAX_GROUP_COUNT * sizeof(Block)) != QOT_CLIENT_OK)
      {
        YACL_THROW("QotClientInterface::Send-ot: qot_client_send failed");
      }
      leftNumOt = leftNumOt - ROT_ONLINE_MAX_GROUP_COUNT;
      count++;
    }
    if (leftNumOt)
    {
      st.u32MsgID++;
      st.u32GroupCount = leftNumOt;
      if (qot_client_send(st, vec1.data() + count * ROT_ONLINE_MAX_GROUP_COUNT * sizeof(Block), vec2.data() + count * ROT_ONLINE_MAX_GROUP_COUNT * sizeof(Block)) != QOT_CLIENT_OK)
      {
        YACL_THROW("QotClientInterface::Send-ot: qot_client_send failed");
      }
    }

    for (size_t i = 0; i < kNumOt; i++)
    {
      memcpy(&send_blocks[i][0], vec1.data() + i * sizeof(Block), sizeof(Block));
      memcpy(&send_blocks[i][1], vec2.data() + i * sizeof(Block), sizeof(Block));
    }
     GetLocalTime("Send end");
  }
} // namespace yacl::crypto
