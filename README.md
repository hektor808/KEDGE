# KEDGE

İngilizce prompt mimarisinin dosya hâli. Metinler Claude dokümanıyla aynı; burada bir kodlama ajanının okuyacağı yerlerde duruyorlar.

## Başlamak için

1. Godot 4.8'i dışa aktarma şablonlarıyla birlikte, ayrıca TrenchBroom, Blender, Python ve Git'i kur.
2. Repoyu klonla: `git clone https://github.com/hektor808/KEDGE`
3. Claude Code'u ya da komut çalıştırabilen başka bir ajanı bu klasörde aç.
4. `prompts/phases.md` içindeki **Phase 0** bloğunu kopyalayıp yapıştır. Ajanla Türkçe konuşabilirsin; sana Türkçe cevap verir, dosyaları İngilizce tutar.
5. Ajan bir aşamayı bitirdiğini söylediğinde oyunu on dakika kendin oyna, `docs/GATES.md` dosyasındaki kapıya bak ve karar ver: geç, düzelt ya da vazgeç.

## Ne nerede

| Yer | İçinde ne var |
| --- | --- |
| `AGENTS.md` | Ajanın her oturumda okuduğu ana prompt. `CLAUDE.md` yalnızca onu çağırır |
| `docs/` | Oyun tasarımı, his sayıları, teknik sözleşme, test düzeni, kapılar, yayın |
| `docs/STATE.md`, `docs/DECISIONS.md`, `docs/CUTS.md` | Projenin hafızası. İlk kararlar ve gerekçeleri yazılı |
| `prompts/` | Sırayla yapıştıracağın aşama promptları, günlük kısa promptlar, motor veya fikir değiştirme promptları |
| `.claude/agents/` | On eleştirmen: işi kendisi yapmamış, yalnızca kanıta bakan ajanlar |
| `tools/sketch/` | Geri çağırma kuralını sınayan küçük 2B simülasyon |

## Yalnızca sohbet penceresi kullanıyorsan

`ALL-IN-ONE.md` dosyasını sohbete ekle, `prompts/swaps.md` sonundaki "Another AI tool" bloğunu yapıştır ve Phase 0 ile başla.

## Bilmen gerekenler

- Savaş sayıları 2B bot simülasyonundan geliyor. Kuralın işe yaradığını gösteriyorlar, eğlenceli olduğunu değil. Onu ikinci kapıda sen ve üç yabancı oyuncu göreceksiniz.
- Örnek GDScript kodunun sözdizimi ve hesabı kontrol edildi, ama Godot içinde henüz çalıştırılmadı.
- KEDGE geçici bir isim. Mağaza sayfası açmadan önce marka araştırması yap.
