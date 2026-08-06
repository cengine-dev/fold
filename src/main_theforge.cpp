// main_theforge.cpp — entry point da plataforma The-Forge em MODO BIBLIOTECA +
// composition root do jogo (mesmo padrao dos irmaos): o main vive fora da
// plataforma e do pacote do jogo, e e onde todas as instancias e injecoes
// principais acontecem.
//
//   main()
//     -> initMemAlloc/initFileSystem/initLog   subsistemas de processo (na
//                                              ordem do WindowsMain)
//     -> composicao: repositorio de cenas -> router (estado inicial = splash)
//        -> GameRouter (FlowRouter da cengine + vocabulario) -> factories de
//        cena, que recebem o TECLADO DA PORTA (cengine::input::Keyboard)
//     -> EngineManager::owned(TheForgeWindowManager{desc}, GameManager)
//     -> engine.start()   loop da cengine: window.update() -> fases do jogo
//                         (input -> update(dt fixo) 0..N -> render) ->
//                         window.present(); shouldExit() ou shouldClose()
//                         encerram; cleanup() roda no fim do start()
//
// Este e o CASCO (task 01): fluxo splash->menu->game->exit, uma tela, e uma cena
// de jogo que so prova que a plataforma esta de pe. Sem cao, sem ovelha, sem
// sprites e sem audio — cada colaborador entra no degrau que o forca.
//
// Este main NAO e um alvo CMake: compila no FoldForge.vcxproj (MSBuild),
// que reutiliza a cadeia de build do The-Forge — dai os subsistemas de processo
// e os exports do Agility SDK aqui dentro.

// cengine + jogo — C++ puro, ANTES dos headers do The-Forge (IMemory.h por ultimo).
#include <cengine/core/EngineManager.hpp>
#include <cengine/routing/GameManager.hpp>
#include <cengine/routing/RouterInMemory.hpp>
#include <cengine/routing/SceneRepository.hpp>

#include "fold/app/GameRouter.h"
#include "fold/app/state/StateGame.h"

#include "platform/theforge/src/FoldForge/ForgeSceneFactory.h"

// platform-theforge-common (checkout irmao; include path no vcxproj)
#include "ForgeUi.h"
#include "TheForgeWindowManager.h"

#include <memory>

#include "Common_3/OS/Interfaces/IOperatingSystem.h" // UINT dos exports do Agility
#include "Common_3/Utilities/Interfaces/IFileSystem.h"
#include "Common_3/Utilities/Interfaces/ILog.h"

#include "Common_3/Utilities/Interfaces/IMemory.h" // deve ser o ultimo include

// O DEFINE_APPLICATION_MAIN exportava estes simbolos para ativar o Agility SDK
// do D3D12 (D3D12Core.dll copiada para a pasta do exe). Sem IApp, exportamos por
// conta propria — D3D12_AGILITY_SDK_VERSION vem do TF_Shared.props.
extern "C"
{
    __declspec(dllexport) extern const UINT  D3D12SDKVersion = D3D12_AGILITY_SDK_VERSION;
    __declspec(dllexport) extern const char* D3D12SDKPath = "";
}

int main()
{
    constexpr const char* kAppName = "FoldForge";

    // Subsistemas de processo na ordem do WindowsMain; o resto (janela, GPU,
    // fontes) e responsabilidade do TheForgeWindowManager, dentro da cengine.
    if (!initMemAlloc(kAppName))
        return EXIT_FAILURE;

    FileSystemInitDesc fsDesc = {};
    fsDesc.pAppName = kAppName;
    if (!initFileSystem(&fsDesc))
        return EXIT_FAILURE;

    initLog(kAppName, DEFAULT_LOG_LEVEL);

    {
        // composicao do jogo: quem conhece o grafo inteiro (dominio + cenas +
        // engine) e so este arquivo
        auto sceneRepository = std::make_unique<cengine::routing::SceneRepository>();
        cengine::routing::ISceneRepository& sceneRepositoryRef = *sceneRepository;

        const auto router =
            std::make_shared<cengine::routing::RouterInMemory>(std::move(sceneRepository), std::make_unique<InitialSG>());

        const auto gameRouter = std::make_shared<GameRouter>(router);

        // O teclado da PORTA (cengine::input): o casco captura e empurra, as
        // cenas leem. Vive no ForgeUi (sobrevive a todas as cenas).
        ForgeSceneFactory::populateForgeScenes(sceneRepositoryRef, gameRouter, forgeui::keyboard());

        // Casco do common: fonte do The-Forge, os DOIS batchers DESLIGADOS. O
        // casco e so de texto.
        //
        // O forgesprite liga no degrau 11 (arte). O forgeline ligou AQUI, no
        // degrau 02, porque o consumidor dele chegou aqui: **o raio de presenca
        // do cao**.
        //
        // Ele nao e decoracao — e a regra do jogo desenhada. Sem ver onde a linha
        // esta, o jogador nao tem como aprender onde ela esta, e o degrau nao
        // teria como ser validado jogando. O plano previa o forgeline para "o
        // degrau em que aparecer geometria que precise de posicao exata"; era
        // este.
        TheForgeWindowDesc windowDesc = {};
        windowDesc.appName = kAppName;
        windowDesc.width = 1280;
        windowDesc.height = 720;
        windowDesc.fontPath = "TitilliumText/TitilliumText-Bold.otf";
        windowDesc.sprites.atlasPath = nullptr;
        windowDesc.lines.enabled = true;

        // Modo PROPRIO por construcao: a cengine dirige o loop e o The-Forge
        // entra como biblioteca atras do IWindowManager.
        auto engine = cengine::core::EngineManager::owned(
            std::make_unique<TheForgeWindowManager>(windowDesc),
            std::make_unique<cengine::routing::GameManager>(router));

        engine.start(); // bloqueia ate o jogo rotear para "exit" OU a janela
                        // pedir para fechar (o X, via shouldClose()); o
                        // cleanup() roda no fim do start()
    }

    LOGF(eINFO, "[fold] loop da cengine encerrado");

    exitLog();
    exitFileSystem();
    exitMemAlloc();
    return 0;
}
