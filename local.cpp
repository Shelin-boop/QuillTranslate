#include "local.h"
#include "llama.h"
#include <memory>
#include <vector>

QString generate(const QString &path, QString instruction, QString passage,
                 int threads, std::atomic_bool *stop) {
  try {
    static const bool init = [] {
      llama_log_set([](ggml_log_level, const char *, void *) {}, nullptr);
      llama_backend_init();
      return true;
    }();
    Q_UNUSED(init);
    auto mp = llama_model_default_params();
    mp.n_gpu_layers = 0;
    mp.progress_callback = [](float, void *p) {
      return !static_cast<std::atomic_bool *>(p)->load();
    };
    mp.progress_callback_user_data = stop;
    std::unique_ptr<llama_model, decltype(&llama_model_free)> model(
        llama_model_load_from_file(path.toUtf8().constData(), mp),
        llama_model_free);
    if (!model || *stop)
      return {};
    auto cp = llama_context_default_params();
    cp.n_ctx = 4096;
    cp.n_batch = 512;
    cp.n_ubatch = 128;
    cp.n_threads = cp.n_threads_batch = threads;
    std::unique_ptr<llama_context, decltype(&llama_free)> ctx(
        llama_init_from_model(model.get(), cp), llama_free);
    if (!ctx)
      return {};
    llama_set_abort_callback(
        ctx.get(),
        [](void *p) { return static_cast<std::atomic_bool *>(p)->load(); },
        stop);
    auto vocab = llama_model_get_vocab(model.get());
    // Do not let pasted text inject ChatML role delimiters.
    instruction.replace("<|", "< |");
    passage.replace("<|", "< |");
    auto prompt = ("<|im_start|>system\n" + instruction +
                   "<|im_end|>\n<|im_start|>user\n" + passage +
                   "<|im_end|>\n<|im_start|>assistant\n<think>\n\n</think>\n\n")
                      .toUtf8();
    std::vector<llama_token> ids(4096);
    int n = llama_tokenize(vocab, prompt.data(), prompt.size(), ids.data(),
                           ids.size(), false, true);
    if (n <= 0 || n > 3500)
      return {};
    for (int pos = 0; pos < n; pos += 512) {
      if (*stop || llama_decode(ctx.get(), llama_batch_get_one(
                                               ids.data() + pos,
                                               std::min(512, n - pos))) != 0)
        return {};
    }
    std::unique_ptr<llama_sampler, decltype(&llama_sampler_free)> sampler(
        llama_sampler_init_greedy(), llama_sampler_free);
    QByteArray text;
    for (int i = 0; i < std::min(1400, 4096 - n) && !*stop; ++i) {
      auto token = llama_sampler_sample(sampler.get(), ctx.get(), -1);
      if (llama_vocab_is_eog(vocab, token))
        return QString::fromUtf8(text).trimmed();
      char piece[1024];
      int len =
          llama_token_to_piece(vocab, token, piece, sizeof(piece), 0, false);
      if (len < 0)
        return {};
      text.append(piece, len);
      if (llama_decode(ctx.get(), llama_batch_get_one(&token, 1)) != 0)
        return {};
    }
  } catch (const std::exception &) {
    return {};
  }
  return {};
}
