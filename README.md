# DummyDataGenerator - Dummy 데이터 생성 Tool PoC

반도체 시료 생산주문관리 시스템의 미션1 PoC 중 **Dummy 데이터 생성 Tool**을 검증하는
독립 저장소입니다. 테스트에 필요한 더미 시료/주문 데이터를 무작위로 생성하여,
[DataPersistence](https://github.com/J2Yoon/DataPersistence-megacoffee-0715)
PoC가 정의한 JSON 저장소(`samples.json`, `orders.json`)에 그대로 **추가**합니다.
콘솔 기반 C++20 애플리케이션으로 작성했습니다.

## 핵심 동작 : "추가", 덮어쓰지 않음

- 기존에 저장된 시료 ID(`S-XXX`), 주문번호(`ORD-XXXX`)를 확인해 **다음 번호부터 이어서** 생성하므로
  기존 데이터와 충돌하거나 덮어쓰지 않습니다.
- 실제 저장은 DataPersistence PoC와 동일한 `JsonSampleRepository` / `JsonOrderRepository`의
  `Create()`를 통해 이뤄지므로, 저장 로직 자체는 두 PoC가 동일한 방식으로 동작합니다.
- 더미 주문은 반드시 등록되어 있는 시료를 무작위로 참조해서 생성하므로, 시료가 하나도 없으면
  먼저 더미 시료를 생성하라는 안내를 표시합니다.

## 데이터 소스

- 기본 경로 : 실행 파일 기준 `data/samples.json`, `data/orders.json`
- 실행 시 첫 번째 인자로 다른 데이터 폴더를 지정할 수 있습니다. 예를 들어 DataPersistence
  PoC가 사용하는 폴더를 그대로 가리켜 그 쪽 데이터에 더미 데이터를 추가할 수도 있습니다.
  ```
  DummyDataGenerator.exe ..\DataPersistence\data
  ```

## 계층 구조

```
Json/           Value(JSON 값 표현), FileIO(파일 읽기/쓰기) - DataPersistence와 동일한 자체 구현
Models/         Sample, Order, OrderStatus - 순수 데이터
Repositories/   ISampleRepository / IOrderRepository 인터페이스 +
                JsonSampleRepository / JsonOrderRepository (JSON 파일 기반 CRUD, DataPersistence와 동일)
Generators/     DummySampleGenerator, DummyOrderGenerator - 기존 ID와 겹치지 않는 무작위 더미 데이터 생성
Views/          ConsoleView - 콘솔 입출력 헬퍼
main.cpp        생성 개수를 입력받아 더미 데이터를 만들고 저장소에 추가하는 메뉴
```

## 주요 기능

- **더미 시료 생성** : 개수를 입력하면 소재/규격을 조합한 시료명, 평균 생산시간(0.2~1.2분),
  수율(0.70~0.99), 재고(0~600 ea)를 무작위로 채운 시료를 생성해 저장
- **더미 주문 생성** : 개수를 입력하면 등록된 시료 중 무작위로 하나를 골라, 고객사/수량(10~500 ea)/
  주문 상태(RESERVED/PRODUCING/CONFIRMED/RELEASED/REJECTED, 정상 흐름 상태에 가중치)를
  무작위로 채운 주문을 생성해 저장
- **현재 데이터 현황** : 저장된 시료 종수·총 재고, 주문 건수 요약 확인

## 빌드 및 실행

Visual Studio 2022 이상(C++20, MSVC v145 툴셋) 또는 MSBuild로 빌드합니다.

```
msbuild DummyDataGenerator.vcxproj /p:Configuration=Debug /p:Platform=x64
```

빌드 후 `x64/Debug/DummyDataGenerator.exe`를 실행하면 메뉴가 표시됩니다.
더미 시료를 먼저 생성한 뒤 더미 주문을 생성하고, 다시 실행해도 이전 데이터에 이어서
추가되는 것을 확인할 수 있습니다.
