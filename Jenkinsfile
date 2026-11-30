def buildVersion = "0.0.0"
def GPU_AGENT_LABEL = "nvidia-gpu-docker-slow"

pipeline {
    agent {
        label GPU_AGENT_LABEL
    }
    environment {
        JENKINS_NEXUS_CREDS = credentials("jenkins")
        DEV_REGISTRY = 'registry.dev.noctuai.com'
        PROD_REGISTRY = 'registry.noctuai.com'
    }
    stages {
        stage("Read version") {
            steps {
                script {
                    buildVersion = readFile("sources/version.txt").trim()
                }
            }
        }

        stage("Build dev image") {
            when {
                not {
                    branch "master"
                }
            }
            steps {
                script {
                    sh 'echo $JENKINS_NEXUS_CREDS_PSW | docker login -u $JENKINS_NEXUS_CREDS_USR --password-stdin $DEV_REGISTRY'
                    dir ('dev') {
                        sh "docker build --secret id=NEXUS_PASSWD,env=JENKINS_NEXUS_CREDS_PSW --secret id=NEXUS_LOGIN,env=JENKINS_NEXUS_CREDS_USR -t nct-vpa-cpp-dev ."
                    }
                }
            }
        }

        stage("Build") {
            when {
                not {
                    branch "master"
                }
            }
            steps {
                script {
                    sh 'mkdir -p /data/edge-appliance/'
                    withCredentials([file(credentialsId: 'mlflow_env_file', variable: 'env_file')]) {
                        writeFile file: './sources/.local_config/mlflow.env', text: readFile(env_file)
                        sh 'echo $JENKINS_NEXUS_CREDS_PSW | docker login -u $JENKINS_NEXUS_CREDS_USR --password-stdin $DEV_REGISTRY'
                        sh "make build_release_jenkins"
                    }
                }
            }
        }

        stage("Test") {
            when {
                not {
                    branch "master"
                }
            }
            steps {
                script {
                    sh 'echo $JENKINS_NEXUS_CREDS_PSW | docker login -u $JENKINS_NEXUS_CREDS_USR --password-stdin $DEV_REGISTRY'
                    sh "make test_jenkins"
                }
            }
        }

        stage("Linter") {
            when {
                branch "develop"
            }
            steps {
                script {
                    sh 'echo $JENKINS_NEXUS_CREDS_PSW | docker login -u $JENKINS_NEXUS_CREDS_USR --password-stdin $DEV_REGISTRY'
                    sh "make linter_check_jenkins"
                }
            }
        }

        stage("Build dev docker images") {
            when {
                branch "v*.*.*"
            }
            environment {
                DOCKER_BUILDKIT=1
            }
            steps {
                script {
                    sh 'echo $JENKINS_NEXUS_CREDS_PSW | docker login -u $JENKINS_NEXUS_CREDS_USR --password-stdin $DEV_REGISTRY'                    
                    sh 'echo $JENKINS_NEXUS_CREDS_PSW | docker login -u $JENKINS_NEXUS_CREDS_USR --password-stdin $PROD_REGISTRY'
                    dir ('runtime') {
                        sh "docker build --secret id=NEXUS_PASSWD,env=JENKINS_NEXUS_CREDS_PSW --secret id=NEXUS_LOGIN,env=JENKINS_NEXUS_CREDS_USR -f Dockerfile.base.x86 --target vpa-standalone -t ${DEV_REGISTRY}/nct/nct-vpa-standalone:${buildVersion}-dev ."
                        sh "docker build --secret id=NEXUS_PASSWD,env=JENKINS_NEXUS_CREDS_PSW --secret id=NEXUS_LOGIN,env=JENKINS_NEXUS_CREDS_USR -f Dockerfile.base.x86 --target vpa-milestone -t ${DEV_REGISTRY}/nct/nct-vpa-milestone:${buildVersion}-dev ."
                        sh "docker push ${DEV_REGISTRY}/nct/nct-vpa-standalone:${buildVersion}-dev"
                        sh "docker push ${DEV_REGISTRY}/nct/nct-vpa-milestone:${buildVersion}-dev"
                    }
                }
            }
        }
        stage("Move images to prod registry") {
            when {
                branch "master"
            }
            steps {
                script {
                    sh 'echo $JENKINS_NEXUS_CREDS_PSW | docker login -u $JENKINS_NEXUS_CREDS_USR --password-stdin $DEV_REGISTRY'
                    sh 'echo $JENKINS_NEXUS_CREDS_PSW | docker login -u $JENKINS_NEXUS_CREDS_USR --password-stdin $PROD_REGISTRY'

                    sh "docker pull $DEV_REGISTRY/nct/nct-vpa-milestone:${buildVersion}-dev"
                    sh "docker pull $DEV_REGISTRY/nct/nct-vpa-standalone:${buildVersion}-dev"

                    sh "docker tag ${DEV_REGISTRY}/nct/nct-vpa-milestone:${buildVersion}-dev ${PROD_REGISTRY}/nct/nct-vpa-milestone:${buildVersion}"
                    sh "docker tag ${DEV_REGISTRY}/nct/nct-vpa-standalone:${buildVersion}-dev ${PROD_REGISTRY}/nct/nct-vpa-standalone:${buildVersion}"

                    sh "docker push ${PROD_REGISTRY}/nct/nct-vpa-standalone:${buildVersion}"
                    sh "docker push ${PROD_REGISTRY}/nct/nct-vpa-milestone:${buildVersion}"
                }
            }
        }
    }
    post {
        success {
            script {
                slackSend(color: "good", message: "VPA C++ build: ${BRANCH_NAME} status: 🟢")

                if (env.BRANCH_NAME.matches("^v[0-9]+.[0-9]+.[0-9]+")) {
                    slackSend(color: "good", message: """🟢VPA C++ deployed dev version: ${buildVersion}.
                                                         |New available images:
                                                         |registry.dev.noctuai/nct/nct-vpa-standalone:${buildVersion}-dev
                                                         |registry.dev.noctuai/nct/nct-vpa-milestone:${buildVersion}-dev
                    """.stripMargin())
                } else if (env.BRANCH_NAME == "master") {
                    slackSend(color: "good", message: """🐳 VPA C++ deployed PROD version: ${buildVersion}.
                                                         |New available images:
                                                         |registry.noctuai/nct/nct-vpa-standalone:${buildVersion}
                                                         |registry.noctuai/nct/nct-vpa-milestone:${buildVersion}
                    """.stripMargin())
                }
            }
        }
        failure {
            script {
                slackSend(color: "danger", message: "VPA C++ build: ${BRANCH_NAME} status: 🔴")

                if (env.BRANCH_NAME.matches("^v[0-9]+.[0-9]+.[0-9]+")) {
                    slackSend(color: "danger", message: "VPA C++ failed to deploy dev version: ${buildVersion}.")
                } else if (env.BRANCH_NAME == "master") {
                    slackSend(color: "danger", message: "VPA C++ failed to move to prod registry: ${buildVersion}.")
                }
            }
        }
    }
}
