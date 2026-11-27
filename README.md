# P2-Sample-Code

Unreal Engine 5.4 기반 3D 액션 전투 프로토타입 P2의 입력 버퍼와 락온 관련 코드입니다.

P2는 Sekiro와 Dark Souls의 전투 구조를 분석하고, 공격, 회피, 방어 기능을 선택해 조합한 개인 프로젝트입니다.

원본 개발은 2024.09 ~ 2025.01 까지 진행되었습니다.

## 상세 내용
- 애니메이션 노티파이 스테이트를 통한 공격, 회피 선입력과 실행
- 화면 좌표 기반 락온 기능
- 마우스(카메라) 입력 방향에 따른 락온 대상 전환
- 락온 대상 표시와 카메라 추적

## 관련 링크

[포트폴리오](https://docs.google.com/presentation/d/1hi5teOiN0uwaN0U5FfNgNGYuGHeDX_BRRA371533BcM/edit?usp=sharing)

<u>[기능별 시연, 실제 전투 영상](https://youtu.be/WBvVblVLE7E)</u>

- 0:00 ~ 약 1:30 : 기능별 시연
- 이후 : 기능 적용 전투 장면


캐릭터 모델, 리깅, 메시 등은 언리얼 엔진 내부 기본 에셋으로 구성되어 있습니다.

이동, 공격, 회피, 방어, 피격, 적 애니메이션은 직접 제작한 에셋입니다.

## 1. 입력 버퍼

행동 중 대기 입력을 받는 것이 허용된 구간에서 다음 공격, 회피를 저장하고, 전환이 허용된 구간에서 실행됩니다.

| 파일 | 역할 |
| --- | --- |
| NotifyStatePendingMotion | 행동 중 대기 입력을 받는 구간을 활성화, 비활성화 |
| PlayerCharacter::SetPendingMotion | 행동 중 대기 입력이 없을 때 입력을 저장 |
| NotifyStatePendingTransition | Begin에서 전환을 허용하고 Tick에서 저장된 행동을 확인해 실행 |

전환 구간 종료 시 전환을 비활성화하고 저장된 입력을 초기화합니다.

![Notify](pics/1.png)

## 2. 락온

일정 반경의 대상들을 모으고 화면 좌표로 전환 후, 지정된 화면 영역 안에서 후보를 뽑습니다.
| 파일 | 역할 |
| --- | --- |
| EnemyTargetPointActor | 적에게 붙이는 락온의 대상 |


- 최초 대상 선택 : 화면 중앙의 X좌표와 차이가 가장 작은 후보 선택
- 대상 전환 : 입력 방향과 화면 중심에서 후보까지의 방향을 정규화 후, 내적 값이 가장 큰 후보 선택
- 선택한 대상에 락온 표시를 띄우거나 갱신하고 대상을 따라 카메라를 회전


PlayerCharacter의 Look, TargetLock, TargetLockedCamera 에서 확인할 수 있습니다.

## 개선점
여기서 소개된 대부분의 기능은 PlayerCharacter에 모여있어 일부 기능을 분리할 수도 있습니다.

## 유의 사항
전체 프로젝트가 아닌 공개를 위해 일부 선별 후 수정을 거친 파일입니다.

BaseCharacter, Blueprint, AnimMontage, 에셋은 포함되어 있지 않습니다.

HUD, 가드, 피해와 관련된 데이터와 처리 내용은 포함되어 있지 않습니다.

이 Repository는 열람용으로, 필요한 에셋과 클래스가 포함되지 않아 단독으로 빌드, 실행할 수 없습니다.